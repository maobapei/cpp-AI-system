/*
================================================================================
Exercise 36: INT4 Nibble Bit-Packing (2 Weights per Byte)
================================================================================

1. AI SYSTEMS CONTEXT
C++ has no native 4-bit integer type. To run 4-bit quantized LLMs (Q4_0, GPTQ, AWQ), inference engines pack two 4-bit values into every uint8_t byte, cutting model RAM by 8x vs. FP32.

2. C++ CRASH-COURSE CONCEPT
An unsigned 4-bit nibble spans [0, 15] (0x0 to 0xF). Two nibbles low and high combine into one byte via uint8_t packed = (high << 4) | (low & 0x0Fu). Unpacking extracts low = packed & 0x0Fu and high = (packed >> 4) & 0x0Fu.

Example:
  uint8_t packed = static_cast<uint8_t>((hi << 4) | (lo & 0x0Fu));
  uint8_t lo_out = packed & 0x0Fu;
  uint8_t hi_out = (packed >> 4) & 0x0Fu;

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void pack_int4(const uint8_t* src_nibbles, uint8_t* dst_packed, size_t num_weights) (where num_weights is even, storing src[2*i] in the low nibble and src[2*i+1] in the high nibble) and void unpack_int4(const uint8_t* src_packed, uint8_t* dst_nibbles, size_t num_weights).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_36.cpp -o ex_36 && ./ex_36

5. HARDWARE & MEMORY HINT
Always mask src_nibbles[2*i] & 0x0Fu before OR-ing so stray upper bits never corrupt the adjacent high nibble.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

void pack_int4(const uint8_t* src_nibbles, uint8_t* dst_packed, size_t num_weights) {
    // TODO: Pack pairs of 4-bit values into num_weights / 2 bytes
}

void unpack_int4(const uint8_t* src_packed, uint8_t* dst_nibbles, size_t num_weights) {
    // TODO: Unpack num_weights / 2 bytes into num_weights values in [0, 15]
}

int main() {
    std::vector<uint8_t> w = {0, 15, 7, 8, 3, 12};
    std::vector<uint8_t> packed(3, 0);
    std::vector<uint8_t> unpacked(6, 0);

    pack_int4(w.data(), packed.data(), 6);
    assert(packed[0] == 0xF0u && packed[1] == 0x87u && packed[2] == 0xC3u);

    unpack_int4(packed.data(), unpacked.data(), 6);
    assert(unpacked == w);
    std::cout << "Ex 36 Passed!\n";
    return 0;
}
