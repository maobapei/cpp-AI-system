/*
================================================================================
Exercise 46: Reusable Lightweight Thread Pool for Zero-Overhead Layer Dispatch
================================================================================

1. AI SYSTEMS CONTEXT
Spawning and joining std::thread objects inside every matrix multiplication (32 layers * 4 projections = 128 thread creations per token) wastes ~1-2 ms of OS syscall overhead per token. A persistent Thread Pool keeps worker threads alive across all layers.

2. C++ CRASH-COURSE CONCEPT
A ThreadPool spawns N worker threads once in its constructor. Workers sleep on a std::condition_variable waiting for a std::function<void()> task or a stop_ flag. A parallel_for helper splits [0, total) into chunks, submits tasks, and waits until all tasks finish.

Example:
  std::function<void()> task = [=, &data]() { compute_chunk(start, end); };

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement class ThreadPool with constructor explicit ThreadPool(size_t num_threads), destructor ~ThreadPool() (joins all workers cleanly), and void parallel_for(size_t total, const std::function<void(size_t, size_t)>& fn) that partitions [0, total) across workers and blocks until all chunks complete.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -pthread -Wall -Wextra -fsanitize=address module_05/ex_46.cpp -o ex_46 && ./ex_46

5. HARDWARE & MEMORY HINT
Use a std::atomic<size_t> remaining_tasks counter paired with a done condition variable (or spin-yield) inside parallel_for so the calling thread only returns once every chunk has completed.
================================================================================
*/

#include <algorithm>
#include <atomic>
#include <cassert>
#include <cmath>
#include <condition_variable>
#include <cstddef>
#include <functional>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

class ThreadPool {
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex mtx_;
    std::condition_variable cv_;
    bool stop_ = false;

public:
    explicit ThreadPool(size_t num_threads) {
        // TODO: Spawn num_threads workers that pop and run tasks until stop_ && tasks_.empty()
    }

    ~ThreadPool() {
        // TODO: Set stop_ = true under lock, notify_all, and join all workers_
    }

    void parallel_for(size_t total, const std::function<void(size_t, size_t)>& fn) {
        // TODO: Split [0, total) across workers_.size() chunks, enqueue, and wait until all finish
    }
};

int main() {
    ThreadPool pool(4);
    std::vector<float> buf(1000, 1.0f);

    for (int iter = 0; iter < 10; ++iter) {
        pool.parallel_for(buf.size(), [&](size_t start, size_t end) {
            for (size_t i = start; i < end; ++i) buf[i] += 2.0f;
        });
    }

    for (float v : buf) assert(std::fabs(v - 21.0f) < 1e-5f);
    std::cout << "Ex 46 Passed!\n";
    return 0;
}
