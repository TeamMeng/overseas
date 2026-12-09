#ifndef OVERSEAS_INCLUDE_OVERSEAS_MUTEX_H
#define OVERSEAS_INCLUDE_OVERSEAS_MUTEX_H

#include <arm_acle.h>
#include <atomic>
#include <mutex>

inline void cpu_relax() noexcept { __yield(); }

namespace overseas {

class Spinlock {
public:
  using Lock = std::lock_guard<Spinlock>;

  Spinlock() noexcept = default;
  ~Spinlock() noexcept = default;

  void lock() noexcept {
    while (m_mutex.test_and_set(std::memory_order_acquire)) {
      while (m_mutex.test(std::memory_order_relaxed)) {
        cpu_relax();
      }
    }
  }

  [[nodiscard]] bool try_lock() noexcept {
    return !m_mutex.test_and_set(std::memory_order_acquire);
  }

  void unlock() noexcept { m_mutex.clear(std::memory_order_release); }

private:
  std::atomic_flag m_mutex = ATOMIC_FLAG_INIT;
};

} // namespace overseas

#endif
