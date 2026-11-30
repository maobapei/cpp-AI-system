/*
================================================================================
Exercise 47: Parallel Batch RMSNorm & Softmax Across CPU Cores
================================================================================

1. AI SYSTEMS CONTEXT
During prompt prefill (batch_seq_len = 512 or 2048), normalization and softmax operate independently on every token row [row, hidden_dim]. Parallelizing across rows gives near-linear multi-core scaling with zero synchronization between rows.

2. C++ CRASH-COURSE CONCEPT
When each row r in [0, num_rows) reads from src + r * dim and writes exclusively to dst + r * dim, rows are embarrassingly parallel—no locks or atomics are needed anywhere in the kernel.

Example:
  // Row r slice starts at base + r * dim
  const float* row_in  = src + r * dim;
  float*       row_out = dst + r * dim;

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void batch_rmsnorm_parallel(const float* src, const float* weight, float* dst, size_t num_rows, size_t dim, float eps, size_t num_threads) that normalizes each row of length dim in parallel across num_threads threads.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -pthread -Wall -Wextra -fsanitize=address module_05/ex_47.cpp -o ex_47 && ./ex_47

5. HARDWARE & MEMORY HINT
Notice that weight (length dim) is read-only across all threads, so every CPU core caches weight in its private L1/L2 cache with zero coherence traffic.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <thread>
#include <vector>

void batch_rmsnorm_parallel(const float* src, const float* weight, float* dst,
                            size_t num_rows, size_t dim, float eps,
                            size_t num_threads) {
    // TODO: Partition rows across num_threads and apply RMSNorm to each row
}

int main() {
    size_t rows = 64, dim = 128;
    std::vector<float> x(rows * dim, 3.0f);
    std::vector<float> w(dim, 2.0f);
    std::vector<float> out(rows * dim, 0.0f);

    batch_rmsnorm_parallel(x.data(), w.data(), out.data(), rows, dim, 1e-5f, 4);
    float expected = 3.0f / std::sqrt(9.0f + 1e-5f) * 2.0f;
    for (float v : out) assert(std::fabs(v - expected) < 1e-5f);
    std::cout << "Ex 47 Passed!\n";
    return 0;
}
