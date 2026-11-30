/*
================================================================================
Exercise 25: Loop Unrolling & Instruction-Level Parallelism in Dot Product
================================================================================

1. AI SYSTEMS CONTEXT
Token-by-token LLM decoding (batch size = 1) performs matrix-vector multiplication (GEMV), which reduces to thousands of dot products. A single accumulator variable stalls the CPU's floating-point pipeline due to loop-carried dependency latency.

2. C++ CRASH-COURSE CONCEPT
Modern CPU cores can execute 2 independent Fused Multiply-Add (FMA) instructions per cycle, each taking ~4 cycles of latency. Unrolling a loop 4x with four independent accumulators (sum0, sum1, sum2, sum3) breaks the dependency chain and saturates CPU execution ports.

Example:
  float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
  size_t i = 0;
  for (; i + 4 <= n; i += 4) {
      s0 += a[i] * b[i]; s1 += a[i+1] * b[i+1]; s2 += a[i+2] * b[i+2]; s3 += a[i+3] * b[i+3];
  }
  for (; i < n; ++i) s0 += a[i] * b[i]; // Scalar cleanup tail

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement float dot_unrolled4(const float* __restrict__ a, const float* __restrict__ b, size_t n) using 4-way loop unrolling with a scalar tail loop so arbitrary lengths (including non-multiples of 4) work accurately.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_03/ex_25.cpp -o ex_25 && ./ex_25

5. HARDWARE & MEMORY HINT
Pairwise tree reduction at the end ((s0 + s1) + (s2 + s3)) also reduces floating-point rounding drift compared to left-to-right sequential summation.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

float dot_unrolled4(const float* __restrict__ a,
                    const float* __restrict__ b, size_t n) {
    // TODO: Your implementation here
    return 0.0f;
}

int main() {
    std::vector<float> a(1003, 1.5f), b(1003, 2.0f); // Non-multiple of 4
    float res = dot_unrolled4(a.data(), b.data(), a.size());
    assert(std::fabs(res - 3009.0f) < 1e-3f);
    assert(dot_unrolled4(nullptr, nullptr, 0) == 0.0f);
    std::cout << "Ex 25 Passed!\n";
    return 0;
}
