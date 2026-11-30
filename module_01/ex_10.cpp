/*
================================================================================
Exercise 10: Module 1 Capstone - Naive FP32 Matrix Multiplication (GEMM)
================================================================================

1. AI SYSTEMS CONTEXT
Over 90% of FLOPs in Transformer prefill and linear projection layers (Q, K, V, O, FFN) are spent in General Matrix Multiplication (GEMM): C = A * B.

2. C++ CRASH-COURSE CONCEPT
Combining exact-width indexing, const-correct raw pointers, and row-major offset arithmetic allows implementing dense linear algebra kernels directly over heap buffers without wrapper overhead.

Example:
  // C[M, N] = A[M, K] * B[K, N]
  for (size_t i = 0; i < M; ++i)
      for (size_t j = 0; j < N; ++j)
          for (size_t k = 0; k < K; ++k)
              C[i * N + j] += A[i * K + k] * B[k * N + j];

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void matmul_naive(const float* A, const float* B, float* C, size_t M, size_t N, size_t K) computing C = A * B where A is [M, K], B is [K, N], and C is [M, N]. Zero-initialize each output element before accumulating over k.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_10.cpp -o ex_10 && ./ex_10

5. HARDWARE & MEMORY HINT
Accumulate the inner dot product into a local register variable float sum = 0.0f; and write C[i * N + j] = sum; once after the k-loop to avoid repeated store-to-load memory traffic.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

void matmul_naive(const float* A, const float* B, float* C,
                  size_t M, size_t N, size_t K) {
    // TODO: Your implementation here
}

int main() {
    // A: 2x3, B: 3x2 -> C: 2x2
    std::vector<float> A = {1, 2, 3,
                            4, 5, 6};
    std::vector<float> B = {7,  8,
                            9,  10,
                            11, 12};
    std::vector<float> C(4, 999.0f); // Intentionally dirty buffer
    matmul_naive(A.data(), B.data(), C.data(), 2, 2, 3);

    assert(std::fabs(C[0] - 58.0f) < 1e-4f);
    assert(std::fabs(C[1] - 64.0f) < 1e-4f);
    assert(std::fabs(C[2] - 139.0f) < 1e-4f);
    assert(std::fabs(C[3] - 154.0f) < 1e-4f);
    std::cout << "Ex 10 Passed! Module 1 Complete.\n";
    return 0;
}
