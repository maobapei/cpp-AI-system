/*
================================================================================
Exercise 33: Compile-Time FP16 -> FP32 Lookup Table via constexpr
================================================================================

1. AI SYSTEMS CONTEXT
Older CPUs without native AVX-FP16 instructions decode 16-bit half-precision weights at zero runtime bit-twiddling cost by indexing a 65,536-entry (256 KiB) precomputed table that fits cleanly in L2 cache.

2. C++ CRASH-COURSE CONCEPT
Functions and variables marked constexpr are evaluated by the compiler at compile time and baked directly into the binary's read-only data segment (.rodata), costing zero startup time.

Example:
  constexpr uint32_t square_ct(uint32_t x) { return x * x; }
  constexpr uint32_t val = square_ct(16); // Computed during compilation

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement constexpr uint32_t fp16_to_fp32_bits(uint16_t h) handling sign (1 bit), exponent (5 bits, bias 15 -> bias 127), mantissa (10 bits), zeros, subnormals, and Inf/NaN, and populate a constexpr std::array<uint32_t, 65536> table at compile time.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_33.cpp -o ex_33 && ./ex_33

5. HARDWARE & MEMORY HINT
For normal FP16 numbers (1 <= e <= 30), the FP32 bits are simply s | ((e + 112) << 23) | (m << 13), where 112 = 127 - 15.
================================================================================
*/

#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>

constexpr uint32_t fp16_to_fp32_bits(uint16_t h) {
    uint32_t s = static_cast<uint32_t>(h & 0x8000u) << 16;
    uint32_t e = (h >> 10) & 0x1Fu;
    uint32_t m = h & 0x03FFu;
    // TODO: Handle e == 0 (zero/subnormal), e == 31 (Inf/NaN), and normal numbers
    return s;
}

constexpr auto build_fp16_lut() {
    std::array<uint32_t, 65536> lut{};
    for (uint32_t i = 0; i < 65536; ++i) {
        lut[i] = fp16_to_fp32_bits(static_cast<uint16_t>(i));
    }
    return lut;
}

constexpr auto FP16_LUT = build_fp16_lut();

int main() {
    // 0x3C00 = 1.0 in FP16; 0xC000 = -2.0 in FP16; 0x7C00 = +Inf
    assert(std::bit_cast<float>(FP16_LUT[0x3C00]) == 1.0f);
    assert(std::bit_cast<float>(FP16_LUT[0xC000]) == -2.0f);
    assert(std::isinf(std::bit_cast<float>(FP16_LUT[0x7C00])));
    std::cout << "Ex 33 Passed! 65536-entry LUT built at compile time.\n";
    return 0;
}
