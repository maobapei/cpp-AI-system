/*
================================================================================
Exercise 35: INT8 Asymmetric Activation Quantization (scale + zero_point)
================================================================================

1. AI SYSTEMS CONTEXT
Post-ReLU or post-softmax activations are strictly non-negative (skewed to [0, max_val]). Asymmetric uint8_t quantization utilizes the full [0, 255] range via a zero-point offset, doubling precision compared to symmetric quantization.

2. C++ CRASH-COURSE CONCEPT
Asymmetric quantization maps [min_val, max_val] to [0, 255] via scale = (max_val - min_val) / 255.0f and zero_point = clamp(round(-min_val / scale), 0, 255). Quantization computes q = clamp(round(x / scale) + zero_point, 0, 255).

Example:
  float x_hat = (static_cast<int32_t>(q) - static_cast<int32_t>(zp)) * scale;

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement struct AsymParams { float scale; uint8_t zero_point; };, AsymParams quantize_uint8_asym(const float* src, uint8_t* dst, size_t n), and void dequantize_uint8_asym(const uint8_t* src, float* dst, size_t n, AsymParams p).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_35.cpp -o ex_35 && ./ex_35

5. HARDWARE & MEMORY HINT
Always cast uint8_t operands to signed int32_t before subtracting zero_point—subtracting two unsigned uint8_t values wraps around modulo 256 when q < zero_point!
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

struct AsymParams {
    float scale;
    uint8_t zero_point;
};

AsymParams quantize_uint8_asym(const float* src, uint8_t* dst, size_t n) {
    // TODO: Find [min_val, max_val], compute scale & zero_point, quantize into dst
    return {1.0f, 0};
}

void dequantize_uint8_asym(const uint8_t* src, float* dst, size_t n, AsymParams p) {
    // TODO: Reconstruct dst[i] = (src[i] - p.zero_point) * p.scale
}

int main() {
    std::vector<float> act = {0.0f, 1.275f, 2.55f};
    std::vector<uint8_t> q(3);
    std::vector<float> recon(3);

    AsymParams p = quantize_uint8_asym(act.data(), q.data(), 3);
    assert(p.zero_point == 0 && std::fabs(p.scale - 0.01f) < 1e-5f);
    assert(q[0] == 0 && q[1] == 128 && q[2] == 255);

    dequantize_uint8_asym(q.data(), recon.data(), 3, p);
    assert(std::fabs(recon[1] - 1.28f) < 1e-4f);
    std::cout << "Ex 35 Passed!\n";
    return 0;
}
