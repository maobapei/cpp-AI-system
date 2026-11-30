/*
================================================================================
Exercise 43: Preventing Cache-Line False Sharing Across Worker Threads
================================================================================

1. AI SYSTEMS CONTEXT
When parallelizing a reduction (such as computing total cross-entropy loss or norm squared across 8 threads), storing each thread's accumulator in adjacent array slots partial[tid] causes catastrophic cache-line ping-ponging across CPU cores.

2. C++ CRASH-COURSE CONCEPT
CPU cache coherence protocols (MESI) track ownership at 64-byte cache-line granularity. When Thread 0 writes partial[0] (bytes 0..7) and Thread 1 writes partial[1] (bytes 8..15), both cores repeatedly invalidate each other's L1 cache line—a phenomenon called False Sharing. Wrapping each per-thread slot in an alignas(64) struct eliminates the contention.

Example:
  struct alignas(64) PaddedCounter {
      double value = 0.0; // Occupies its own exclusive 64-byte cache line
  };

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement double parallel_sum_sq(const float* data, size_t n, size_t num_threads) using a std::vector<PaddedSlot> where struct alignas(64) PaddedSlot { double sum = 0.0; }; so each thread writes to an isolated cache line.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -pthread -Wall -Wextra -fsanitize=address module_05/ex_43.cpp -o ex_43 && ./ex_43

5. HARDWARE & MEMORY HINT
C++17 guarantees that std::vector<T> honors over-aligned types like alignas(64), placing every element on a distinct cache line.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <thread>
#include <vector>

struct alignas(64) PaddedSlot {
    double sum = 0.0;
};

double parallel_sum_sq(const float* data, size_t n, size_t num_threads) {
    // TODO: Accumulate into per-thread PaddedSlot, join, and sum slots
    return 0.0;
}

int main() {
    static_assert(sizeof(PaddedSlot) == 64);
    std::vector<float> v(100000, 2.0f);
    double res = parallel_sum_sq(v.data(), v.size(), 4);
    assert(std::fabs(res - 400000.0) < 1e-3);
    std::cout << "Ex 43 Passed!\n";
    return 0;
}
