#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <vector>

namespace zehnder_comfoair_q {
// Single-threaded. Only read operations are eligible for automatic retry.
// With diagnostics enabled, writes use slots 0/1, reads 2/3. No wire nonce
// exists beyond the sequence, so hold each read slot after completion.
class RmiClient {
public:
  using Bytes = std::vector<uint8_t>;
  using Handler = std::function<bool(const Bytes &)>;
  static constexpr uint32_t TIMEOUT = 1800, GUARD = 5000;
  bool enabled = false;
  uint32_t failures = 0, timeouts = 0, rejected = 0, last_ok = 0;
  bool seen = false;
  bool healthy(uint32_t now) const { return seen && now - last_ok < 100000; }
  bool queue(Bytes cmd, Handler fn, bool urgent = false) {
    if (!fn || !allowed(cmd)) {
      ++rejected;
      return false;
    }
    enabled = true;
    for (size_t i = 0; i < count_; i++)
      if (queue_[i].cmd == cmd) {
        if (i == 0 && active_) {
          if (!urgent)
            return true;
          // A write invalidates any in-flight read of the previous value.
          finish(sent_);
          break;
        }
        if (!urgent)
          return true;
        erase(i);
        break;
      }
    if (count_ == queue_.size()) {
      ++rejected;
      return false;
    }
    const size_t index = urgent ? size_t(active_) : count_;
    for (size_t i = count_; i > index; --i)
      queue_[i] = std::move(queue_[i - 1]);
    queue_[index] = {std::move(cmd), std::move(fn), 0};
    ++count_;
    return true;
  }
  void writing(uint32_t now) {
    last_write_ = now;
    wrote_ = true;
    if (active_) {
      release(now);
      queue_[0].attempts = 0;
    }
  }
  template <class Send>
  void tick(uint32_t now, uint8_t local, uint8_t unit, Send send) {
    if (seen && now - last_ok >= 100000)
      seen = false;
    if (active_ && now - sent_ >= TIMEOUT) {
      ++timeouts;
      fail(now, true);
    }
    if (active_ || !count_ || unit == local ||
        (wrote_ && now - last_write_ < 500))
      return;
    for (unsigned i = 0; i < 2; ++i) {
      unsigned slot = (next_ + i) % 2;
      if (used_[slot] && now - released_[slot] < GUARD)
        continue;
      slot_ = slot;
      next_ = 1 - slot;
      uint32_t prefix = 0x1f000000u | ((slot + 2) << 17);
      expected_ = prefix | (uint32_t(local) << 6) | unit;
      sent_ = now;
      active_ = true;
      block_ = 0;
      data_.clear();
      ++queue_[0].attempts;
      send(prefix | 0x10000u | (uint32_t(unit) << 6) | local, queue_[0].cmd);
      return;
    }
  }
  void receive(uint32_t now, uint32_t frame, const Bytes &payload) {
    if (!active_ || (frame & ~0xc000u) != expected_)
      return;
    if (now - sent_ >= TIMEOUT) {
      ++timeouts;
      fail(now, true);
      return;
    }
    if (frame & 0x8000) {
      fail(now, false);
      return;
    }
    if (payload.empty() || payload.size() > 8) {
      fail(now, true);
      return;
    }
    if (frame & 0x4000) {
      bool last = payload[0] & 128;
      if ((payload[0] & 127) != block_ || payload.size() < 2 ||
          (!last && payload.size() != 8) ||
          data_.size() + payload.size() - 1 > 128) {
        fail(now, true);
        return;
      }
      ++block_;
      data_.insert(data_.end(), payload.begin() + 1, payload.end());
      if (!last)
        return;
    } else {
      if (block_) {
        fail(now, true);
        return;
      }
      data_ = payload;
    }
    const auto cmd = queue_[0].cmd;
    size_t size = cmd.size() == 3 ? 32
                  : cmd[1] == 29  ? 1
                  : cmd[4] == 6   ? 4
                  : cmd[4] == 5   ? 1
                                  : 0;
    if ((size && data_.size() != size) || (!size && data_.size() > 64)) {
      fail(now, true);
      return;
    }
    auto handler = std::move(queue_[0].fn);
    finish(now);
    if (handler(data_)) {
      seen = true;
      last_ok = now;
    } else
      ++failures;
  }

private:
  static bool allowed(const Bytes &c) {
    if (c.size() == 3)
      return c[0] == 128 && c[1] == 3 && c[2] == 1;
    if (c.size() != 5 || c[0] != 1 || c[2] != 1 || c[3] != 16)
      return false;
    return (c[1] == 1 && (c[4] == 4 || c[4] == 5 || c[4] == 6 || c[4] == 8)) ||
           (c[1] == 29 && (c[4] == 4 || c[4] == 6 || c[4] == 7));
  }
  struct Job {
    Bytes cmd;
    Handler fn;
    uint8_t attempts;
  };
  std::array<Job, 8> queue_{};
  size_t count_ = 0;
  uint32_t expected_ = 0, sent_ = 0, last_write_ = 0, released_[2]{};
  bool active_ = false, used_[2]{}, wrote_ = false;
  unsigned slot_ = 0, next_ = 0, block_ = 0;
  Bytes data_;
  void erase(size_t index) {
    for (size_t i = index + 1; i < count_; ++i)
      queue_[i - 1] = std::move(queue_[i]);
    queue_[--count_] = {};
  }
  void release(uint32_t now) {
    active_ = false;
    used_[slot_] = true;
    released_[slot_] = now;
  }
  void finish(uint32_t now) {
    release(now);
    erase(0);
  }
  void fail(uint32_t now, bool retry) {
    ++failures;
    release(now);
    if (!retry || queue_[0].attempts >= 3) {
      erase(0);
      return;
    }
    auto job = std::move(queue_[0]);
    erase(0);
    queue_[count_++] = std::move(job);
  }
};
} // namespace zehnder_comfoair_q
