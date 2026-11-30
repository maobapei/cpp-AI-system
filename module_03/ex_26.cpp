/*
================================================================================
Exercise 26: Single-Pass & Two-Pass RMSNorm Kernel
================================================================================

1. AI SYSTEMS CONTEXT
Every Transformer block in Llama, Mistral, and Qwen executes Root Mean Square Layer Normalization (RMSNorm) twice per layer. Fusing the normalization and affine weight multiplication minimizes DRAM round-trips.

2. C++ CRASH-COURSE CONCEPT
RMSNorm computes rms = 1.0f / std::sqrt((1.0f / N) * sum(x_i^2) + eps) and scales each element by x[i] * inv_rms * weight[i]. Computing the reciprocal square root 1.0f / std::sqrt(...) once outside the output loop avoids executing expensive hardware division inside the loop.

Example:
  float inv_rms = 1.0f / std::sqrt(sum_sq / static_cast<float>(n) + eps);
  for (size_t i = 0; i < n; ++i) out[i] = x[i] * inv_rms * weight[i];

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void rmsnorm_forward(const float* x, const float* weight, float* out, size_t n, float eps = 1e-5f). Support in-place execution when out == x by omitting __restrict__ on out.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_03/ex_26.cpp -o ex_26 && ./ex_26

5. HARDWARE & MEMORY HINT
Because n (hidden_dim, typically 4096 = 16 KiB) fits completely inside a CPU's 32-48 KiB L1 data cache, the second pass over x hits L1 at ~100+ GB/s.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

void rmsnorm_forward(const float* x, const float* weight, float* out,
                     size_t n, float eps = 1e-5f) {
    // TODO: Your implementation here
}

int main() {
    std::vector<float> x = {1.0f, 2.0f, 3.0f, 4.0f}; // mean_sq = 30 / 4 = 7.5
    std::vector<float> w = {1.0f, 0.5f, 1.0f, 2.0f};
    std::vector<float> out(4, 0.0f);

    rmsnorm_forward(x.data(), w.data(), out.data(), 4, 1e-5f);
    float inv_rms = 1.0f / std::sqrt(7.5f + 1e-5f);
    assert(std::fabs(out[0] - 1.0f * inv_rms * 1.0f) < 1e-5f);
    assert(std::fabs(out[3] - 4.0f * inv_rms * 2.0f) < 1e-5f);
    std::cout << "Ex 26 Passed!\n";
    return 0;
}
