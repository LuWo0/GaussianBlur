#include "mutex.hpp"

// puts the lock in the “free” state.
void mutex_init(Mutex *m) { m->locked.store(0, std::memory_order_relaxed); }

//  if locked is 0, atomically set it to 1 and return (you hold the lock). If it
//  fails, another thread holds it; the inner loop spins on loads
//  to avoid hammering compare_exchange every iteration.
void mutex_lock(Mutex *m) {
  while (1) {
    int expected = 0;
    if (m->locked.compare_exchange_weak(expected, 1, std::memory_order_acquire,
                                        std::memory_order_acquire)) {
      return;
    }

    expected = 0;
    while (m->locked.load(std::memory_order_relaxed) != 0) { // spining
    }
  }
}
// release store to 0 so prior writes (e.g. to next_row) are visible to the next
// thread that **acquire**s the lock.
void mutex_unlock(Mutex *m) { m->locked.store(0, std::memory_order_release); }

void gather(std::atomic_int threads[], int gather_id, int thread_id,
            int thread_count) {
  threads[thread_id].fetch_add(1);
  while (1) {
    int breakout = 1;

    for (int i = 0; i < thread_count; i++) {
      if (threads[i].load() < gather_id) {
        breakout = 0;
      }
    }
    if (breakout == 1)
      break;
  }
}
