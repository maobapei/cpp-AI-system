/*
================================================================================
Exercise 45: Lock-Free Single-Producer Single-Consumer (SPSC) Ring Buffer
================================================================================

1. AI SYSTEMS CONTEXT
Streaming generated token IDs from the C++ GPU/CPU inference worker thread to the HTTP/SSE detokenizer thread requires ultra-low latency without lock contention—a classic Single-Producer Single-Consumer (SPSC) lock-free queue.

2. C++ CRASH-COURSE CONCEPT
In an SPSC ring buffer of capacity N, only the Producer writes head_ and only the Consumer writes tail_. Using memory_order_release when publishing the updated index and memory_order_acquire when reading the peer's index guarantees the slot payload is visible across CPU cores without locks.

Example:
  size_t h = head_.load(std::memory_order_relaxed);
  size_t next_h = (h + 1) % Capacity;
  if (next_h == tail_.load(std::memory_order_acquire)) return false; // Full
  buf_[h] = item;
  head_.store(next_h, std::memory_order_release);

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement template <typename T, size_t Capacity> class SPSCRingBuffer with bool try_push(const T& item) and bool try_pop(T& out). Note that a ring buffer of array size Capacity holds up to Capacity - 1 items so head == tail unambiguously means empty.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -pthread -Wall -Wextra -fsanitize=address module_05/ex_45.cpp -o ex_45 && ./ex_45

5. HARDWARE & MEMORY HINT
Place head_ and tail_ on separate alignas(64) cache lines so the producer and consumer threads do not cause false sharing on each other's atomic indices.
================================================================================
*/

#include <array>
#include <atomic>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <thread>

template <typename T, size_t Capacity>
class SPSCRingBuffer {
    static_assert(Capacity >= 2, "Capacity must be at least 2");
    std::array<T, Capacity> buffer_{};
    alignas(64) std::atomic<size_t> head_{0};
    alignas(64) std::atomic<size_t> tail_{0};

public:
    bool try_push(const T& item) {
        // TODO: Producer pushes item if not full; publish head_ with memory_order_release
        return false;
    }

    bool try_pop(T& out) {
        // TODO: Consumer pops item if not empty; publish tail_ with memory_order_release
        return false;
    }
};

int main() {
    SPSCRingBuffer<int32_t, 16> ring;
    constexpr int NUM_TOKENS = 5000;

    std::thread producer([&]() {
        for (int32_t tok = 1; tok <= NUM_TOKENS; ++tok) {
            while (!ring.try_push(tok)) {
                std::this_thread::yield();
            }
        }
    });

    int64_t sum = 0;
    std::thread consumer([&]() {
        for (int i = 0; i < NUM_TOKENS; ++i) {
            int32_t tok = 0;
            while (!ring.try_pop(tok)) {
                std::this_thread::yield();
            }
            sum += tok;
        }
    });

    producer.join();
    consumer.join();
    assert(sum == static_cast<int64_t>(NUM_TOKENS) * (NUM_TOKENS + 1) / 2);
    std::cout << "Ex 45 Passed! Lock-free SPSC streamed " << NUM_TOKENS << " tokens.\n";
    return 0;
}
