/*
================================================================================
Exercise 31: IEEE-754 Bit Inspection with C++20 std::bit_cast
================================================================================

1. AI SYSTEMS CONTEXT
Understanding weight compression (FP32 -> BF16/FP16/FP8) requires inspecting the raw sign, exponent, and mantissa bits of floating-point numbers without triggering C++ strict-aliasing Undefined Behavior.

2. C++ CRASH-COURSE CONCEPT
Casting *(uint32_t*)&f violates C++ strict aliasing rules and breaks under -O2 optimization. C++20's std::bit_cast<uint32_t>(f) reinterprets the exact 32 bits safely at compile/run time. Bitwise shifts (>>) and masks (&) extract specific bitfields.

Example:
  #include <bit>
  #include <cstdint>
  uint32_t bits = std::bit_cast<uint32_t>(-2.0f); // 0xC0000000
  uint32_t sign = (bits >> 31) & 0x1u;            // 1 (negative)

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement struct FP32Parts { uint32_t sign; uint32_t exponent; uint32_t mantissa; }; and FP32Parts unpack_fp32(float x) extracting the 1-bit sign (bit 31), 8-bit exponent (bits 30..23), and 23-bit mantissa (bits 22..0).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_31.cpp -o ex_31 && ./ex_31

5. HARDWARE & MEMORY HINT
Use unsigned literals (0xFFu, 0x7FFFFFu) when masking so right-shifts perform logical zero-fill rather than arithmetic sign extension.
================================================================================
*/

#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>

struct FP32Parts {
    uint32_t sign;
    uint32_t exponent;
    uint32_t mantissa;
};

FP32Parts unpack_fp32(float x) {
    // TODO: Use std::bit_cast<uint32_t>(x) and bitwise shifts/masks
    return {0, 0, 0};
}

int main() {
    // 1.0f -> sign 0, exp 127 (0x7F), mantissa 0
    auto p1 = unpack_fp32(1.0f);
    assert(p1.sign == 0 && p1.exponent == 127 && p1.mantissa == 0);

    // -1.5f -> sign 1, exp 127, mantissa 1 << 22 (0x400000)
    auto p2 = unpack_fp32(-1.5f);
    assert(p2.sign == 1 && p2.exponent == 127 && p2.mantissa == 0x400000u);
    std::cout << "Ex 31 Passed!\n";
    return 0;
}
