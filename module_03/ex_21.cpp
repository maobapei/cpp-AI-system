/*
================================================================================
Exercise 21: Cache-Friendly GEMM via Loop Reordering (i-k-j)
================================================================================

1. AI SYSTEMS CONTEXT
In Exercise 10's i-j-k GEMM, stepping along B[k * N + j] in the innermost k-loop jumps across N floats per iteration, thrashing L1 cache lines. Swapping the inner loops to i-k-j streams both B and C contiguously.

2. C++ CRASH-COURSE CONCEPT
Modern CPUs fetch DRAM in 64-byte cache lines (16 consecutive floats). When the innermost loop increments the rightmost matrix index (j), every cache line fetch yields 16 useful elements instead of 1, often yielding a 5x-15x speedup with identical arithmetic.

Example:
  for (size_t i = 0; i < M; ++i) {
      for (size_t k = 0; k < K; ++k) {
          float a_ik = A[i * K + k]; // Held in register across entire j-loop
          for (size_t j = 0; j < N; ++j) C[i * N + j] += a_ik * B[k * N + j];
      }
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void matmul_ikj(const float* A, const float* B, float* C, size_t M, size_t N, size_t K) using i-k-j loop ordering. Zero out C before accumulating and benchmark its execution time on 256x256 matrices using <chrono>.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_03/ex_21.cpp -o ex_21 && ./ex_21

5. HARDWARE & MEMORY HINT
Because j is now the innermost index, the compiler can auto-vectorize C[i * N + j] += a_ik * B[k * N + j] into packed SIMD FMA (fused multiply-add) instructions.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

void matmul_ikj(const float* A, const float* B, float* C,
                size_t M, size_t N, size_t K) {
    // TODO: Zero C, then implement i-k-j loop order
}

int main() {
    size_t N = 256;
    std::vector<float> A(N * N, 1.0f), B(N * N, 2.0f), C(N * N, 0.0f);

    auto t0 = std::chrono::high_resolution_clock::now();
    matmul_ikj(A.data(), B.data(), C.data(), N, N, N);
    auto t1 = std::chrono::high_resolution_clock::now();

    assert(std::fabs(C[0] - 512.0f) < 1e-3f);
    assert(std::fabs(C.back() - 512.0f) < 1e-3f);
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "Ex 21 Passed! 256x256 i-k-j GEMM: " << ms << " ms\n";
    return 0;
}
