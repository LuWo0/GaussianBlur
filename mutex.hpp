#pragma once
#include <atomic>

struct Mutex {
  std::atomic_int locked;
};

void mutex_init(Mutex *m);
void mutex_lock(Mutex *m);
void mutex_unlock(Mutex *m);
void gather(std::atomic_int threads[], int gather_id, int thread_id,
            int thread_count);
