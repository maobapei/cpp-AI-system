/*
================================================================================
Exercise 37: GGUF Q4_0 Block Quantization & Fused Dequant-Dot Product
================================================================================

1. AI SYSTEMS CONTEXT
In llama.cpp, weights are quantized in blocks of 32 elements (BlockQ4_0: one FP32/FP16 scale + 16 packed bytes = 32 4-bit weights). During inference, weights are never unpacked to a separate float buffer—they are dequantized in registers on the fly inside the dot-product loop.

2. C++ CRASH-COURSE CONCEPT
Each 4-bit unsigned nibble q in [0, 15] represents a signed weight (int(q) - 8) * scale. Fusing dequantization with the activation dot product computes scale * sum((int(q_i) - 8) * act[i]), hoisting the floating-point scale multiplication out of the inner nibble loop.

Example:
  struct BlockQ4_0 {
      float scale;
      uint8_t qs[16]; // 32 packed 4-bit weights
  };

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement BlockQ4_0 quantize_block_q4_0(const float* src32) (mapping [-max_abs, +max_abs] via scale = max_abs / 7.0f, shifting signed [-7, +7] by +8 into [1, 15]) and float dot_q4_0_f32(const BlockQ4_0* blocks, const float* act, size_t num_blocks).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_04/ex_37.cpp -o ex_37 && ./ex_37

5. HARDWARE & MEMORY HINT
Because BlockQ4_0 takes 20 bytes instead of 128 bytes for 32 weights (6.4x compression), memory-bound LLM token generation speeds up proportionally.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

struct BlockQ4_0 {
    float scale;
    uint8_t qs[16];
};

BlockQ4_0 quantize_block_q4_0(const float* src32) {
    // TODO: Compute scale = max_abs / 7.0f, quantize & pack 32 weights
    return {};
}

float dot_q4_0_f32(const BlockQ4_0* blocks, const float* act, size_t num_blocks) {
    // TODO: Fused on-the-fly dequantization and dot product across num_blocks * 32 elements
    return 0.0f;
}

int main() {
    std::vector<float> w(32, 0.7f);
    w[0] = -0.7f;
    std::vector<float> x(32, 1.0f);

    BlockQ4_0 blk = quantize_block_q4_0(w.data());
    float approx_dot = dot_q4_0_f32(&blk, x.data(), 1);
    // Exact dot = -0.7 + 31 * 0.7 = 21.0
    assert(std::fabs(approx_dot - 21.0f) < 1e-4f);
    std::cout << "Ex 37 Passed! Fused Q4_0 dot = " << approx_dot << "\n";
    return 0;
}
