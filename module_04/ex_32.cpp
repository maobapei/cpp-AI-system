/*
================================================================================
Exercise 32: Manual FP32 <-> BF16 (Brain Floating Point) Conversion
================================================================================

1. AI SYSTEMS CONTEXT
BF16 is the universal training and inference format on NVIDIA Ampere/Hopper GPUs and TPUs because it keeps FP32's full 8-bit dynamic range while halving memory footprint to 16 bits.

2. C++ CRASH-COURSE CONCEPT
A BF16 value is literally the upper 16 bits of an IEEE-754 FP32 number (1 sign + 8 exponent + 7 mantissa bits). Converting BF16 -> FP32 shifts left by 16 bits; converting FP32 -> BF16 with round-to-nearest-even adds a rounding bias before shifting right by 16.

Example:
  uint16_t fp32_to_bf16_trunc(float f) {
      return static_cast<uint16_t>(std::bit_cast<uint32_t>(f) >> 16);
  }
  float bf16_to_fp32(uint16_t bf) {
      return std::bit_cast<float>(static_cast<uint32_t>(bf) << 16);
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement uint16_t fp32_to_bf16_rne(float f) using round-to-nearest-even (if not NaN, add 0x7FFFu + ((bits >> 16) & 1u) before >> 16; if NaN, force quiet NaN bit 0x0040u so it never becomes Inf) and float bf16_to_fp32(uint16_t bf).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_32.cpp -o ex_32 && ./ex_32

5. HARDWARE & MEMORY HINT
Round-to-nearest-even prevents systematic upward bias across millions of weight updates during mixed-precision accumulation.
================================================================================
*/

#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>

uint16_t fp32_to_bf16_rne(float f) {
    // TODO: Handle NaN safely, apply round-to-nearest-even bias, shift right 16
    return 0;
}

float bf16_to_fp32(uint16_t bf) {
    // TODO: Shift left 16 and bit_cast back to float
    return 0.0f;
}

int main() {
    uint16_t bf = fp32_to_bf16_rne(3.1415926f);
    float back = bf16_to_fp32(bf);
    assert(std::fabs(back - 3.140625f) < 1e-5f);
    assert(std::isnan(bf16_to_fp32(fp32_to_bf16_rne(NAN))));
    std::cout << "Ex 32 Passed!\n";
    return 0;
}
