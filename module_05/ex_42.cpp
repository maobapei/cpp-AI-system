/*
================================================================================
Exercise 42: Thread-Safe Request Queue with std::mutex & std::condition_variable
================================================================================

1. AI SYSTEMS CONTEXT
In an inference server (like vLLM's API frontend), concurrent HTTP handler threads push incoming prompt requests into a shared queue while the scheduler thread pops batches without busy-spinning at 100% CPU.

2. C++ CRASH-COURSE CONCEPT
std::mutex protects shared data structures from data races, locked safely via RAII std::lock_guard or std::unique_lock. std::condition_variable::wait(lock, predicate) atomically unlocks the mutex and sleeps until another thread calls notify_one().

Example:
  std::unique_lock<std::mutex> lk(mtx_);
  cv_.wait(lk, [&] { return !queue_.empty() || closed_; });

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement class RequestQueue supporting void push(int req_id), bool pop(int& out_id) (blocks until an item arrives or the queue is closed, returning false when closed and empty), and void close().

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -pthread -Wall -Wextra -fsanitize=address module_05/ex_42.cpp -o ex_42 && ./ex_42

5. HARDWARE & MEMORY HINT
Always pass a predicate lambda to cv_.wait(lk, pred) to defend against OS spurious wakeups.
================================================================================
*/

#include <cassert>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

class RequestQueue {
    std::mutex mtx_;
    std::condition_variable cv_;
    std::queue<int> q_;
    bool closed_ = false;

public:
    void push(int req_id) {
        // TODO: Lock, push, notify_one
    }

    bool pop(int& out_id) {
        // TODO: Wait until !q_.empty() || closed_; return false if empty && closed_
        return false;
    }

    void close() {
        // TODO: Set closed_ = true and notify_all
    }
};

int main() {
    RequestQueue rq;
    int sum = 0;
    std::thread consumer([&]() {
        int id;
        while (rq.pop(id)) sum += id;
    });

    rq.push(10); rq.push(20); rq.push(30);
    rq.close();
    consumer.join();
    assert(sum == 60);
    std::cout << "Ex 42 Passed!\n";
    return 0;
}
