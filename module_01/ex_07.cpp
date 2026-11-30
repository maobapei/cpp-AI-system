/*
================================================================================
Exercise 07: 3D/4D Multi-Head Attention Tensor Indexing
================================================================================

1. AI SYSTEMS CONTEXT
Multi-head self-attention tensors have logical shape [batch, num_heads, seq_len, head_dim] (BHSD). Translating 4D coordinates into a flat physical memory offset is fundamental to writing custom attention kernels.

2. C++ CRASH-COURSE CONCEPT
For a contiguous 4D tensor with dimensions [D0, D1, D2, D3], the stride of each dimension is the product of all inner dimensions to its right: S3 = 1, S2 = D3, S1 = D2 * D3, S0 = D1 * D2 * D3. The flat offset is i0 * S0 + i1 * S1 + i2 * S2 + i3 * S3.

Example:
  size_t offset_4d(size_t b, size_t h, size_t s, size_t d,
                   size_t H, size_t S, size_t D) {
      return ((b * H + h) * S + s) * D + d; // Horner's rule minimizes multiplications
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement float get_bhsd(const float* tensor, size_t B, size_t H, size_t S, size_t D, size_t b, size_t h, size_t s, size_t d) and void set_bhsd(float* tensor, size_t B, size_t H, size_t S, size_t D, size_t b, size_t h, size_t s, size_t d, float val). Use assert to validate that every index is strictly within bounds.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_07.cpp -o ex_07 && ./ex_07

5. HARDWARE & MEMORY HINT
Grouping the index expression via Horner's method (((b * H + h) * S + s) * D + d) reduces 6 integer multiplications down to 3.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

void set_bhsd(float* tensor, size_t B, size_t H, size_t S, size_t D,
              size_t b, size_t h, size_t s, size_t d, float val) {
    // TODO: Your implementation here
}

float get_bhsd(const float* tensor, size_t B, size_t H, size_t S, size_t D,
               size_t b, size_t h, size_t s, size_t d) {
    // TODO: Your implementation here
    return 0.0f;
}

int main() {
    size_t B = 2, H = 4, S = 8, D = 16;
    std::vector<float> q(B * H * S * D, 0.0f);
    set_bhsd(q.data(), B, H, S, D, 1, 3, 7, 15, 42.5f);
    assert(q.back() == 42.5f); // Last element of tensor
    assert(get_bhsd(q.data(), B, H, S, D, 1, 3, 7, 15) == 42.5f);
    std::cout << "Ex 07 Passed!\n";
    return 0;
}
