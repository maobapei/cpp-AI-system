/*
================================================================================
Exercise 41: Multi-Core Row-Parallel GEMV with std::thread
================================================================================

1. AI SYSTEMS CONTEXT
A single CPU core can only saturate ~25-40 GB/s of DRAM bandwidth, whereas an 8-core server or laptop CPU reaches 80-200 GB/s. Partitioning GEMV output rows across worker threads is essential for fast CPU LLM decoding.

2. C++ CRASH-COURSE CONCEPT
std::thread spawns an OS thread executing a callable (such as a C++ lambda [&]() { ... }). Every spawned thread must be joined via t.join() before the function exits so worker threads finish writing before stack variables are destroyed.

Example:
  #include <thread>
  std::thread worker([&]() { /* access captured local variables by ref */ });
  worker.join(); // Wait for completion

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void gemv_parallel_threads(const float* W, const float* x, float* out, size_t rows, size_t cols, size_t num_threads) splitting the rows into contiguous chunks across num_threads worker threads.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -pthread -Wall -Wextra -fsanitize=address module_05/ex_41.cpp -o ex_41 && ./ex_41

5. HARDWARE & MEMORY HINT
Compute chunk size as size_t chunk = (rows + num_threads - 1) / num_threads; so uneven row counts like 103 across 4 threads never leave trailing rows uncomputed.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <thread>
#include <vector>

void gemv_parallel_threads(const float* W, const float* x, float* out,
                           size_t rows, size_t cols, size_t num_threads) {
    // TODO: Partition [0, rows) into chunks, launch std::threads, and join all
}

int main() {
    size_t R = 103, C = 64;
    std::vector<float> W(R * C, 1.0f), x(C, 2.0f), out(R, 0.0f);
    gemv_parallel_threads(W.data(), x.data(), out.data(), R, C, 4);
    for (float v : out) assert(std::fabs(v - 128.0f) < 1e-4f);
    std::cout << "Ex 41 Passed!\n";
    return 0;
}
