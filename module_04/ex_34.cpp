/*
================================================================================
Exercise 34: INT8 Symmetric Per-Tensor Quantization & Dequantization
================================================================================

1. AI SYSTEMS CONTEXT
Quantizing FP32 weights to signed int8_t reduces memory bandwidth by 4x and unlocks integer dot-product instructions (VNNI / DP4A) with minimal perplexity degradation.

2. C++ CRASH-COURSE CONCEPT
Symmetric INT8 quantization maps [-max_abs, +max_abs] onto [-127, +127] using a single scaling factor scale = max_abs / 127.0f. Quantizing computes q = clamp(round(x / scale), -127, 127), and dequantizing reconstructs x_hat = q * scale.

Example:
  int32_t q = static_cast<int32_t>(std::lround(x / scale));
  int8_t clamped = static_cast<int8_t>(std::clamp(q, -127, 127));

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement float quantize_int8_sym(const float* src, int8_t* dst, size_t n) returning the computed scale (handle all-zero inputs safely by returning 1.0f and writing zeros), and void dequantize_int8_sym(const int8_t* src, float* dst, size_t n, float scale).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_34.cpp -o ex_34 && ./ex_34

5. HARDWARE & MEMORY HINT
Multiplying by the precomputed reciprocal inv_scale = 1.0f / scale inside the quantization loop replaces slow floating-point division with fast multiplication.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

float quantize_int8_sym(const float* src, int8_t* dst, size_t n) {
    // TODO: Find max(|src[i]|), compute scale, quantize into dst
    return 1.0f;
}

void dequantize_int8_sym(const int8_t* src, float* dst, size_t n, float scale) {
    // TODO: Reconstruct dst[i] = src[i] * scale
}

int main() {
    std::vector<float> w = {-1.27f, 0.0f, 0.635f, 1.27f};
    std::vector<int8_t> q(4);
    std::vector<float> recon(4);

    float scale = quantize_int8_sym(w.data(), q.data(), 4);
    assert(q[0] == -127 && q[1] == 0 && q[2] == 64 && q[3] == 127);

    dequantize_int8_sym(q.data(), recon.data(), 4, scale);
    assert(std::fabs(recon[2] - 0.64f) < 1e-4f);
    std::cout << "Ex 34 Passed!\n";
    return 0;
}
