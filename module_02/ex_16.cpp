/*
================================================================================
Exercise 16: Non-Owning Tensor Views with C++20 std::span
================================================================================

1. AI SYSTEMS CONTEXT
During KV-cache attention, a kernel needs to inspect a contiguous slice of cached token vectors (e.g., tokens [0 .. cur_pos]) out of a pre-allocated max_seq_len buffer without allocating or copying a new vector.

2. C++ CRASH-COURSE CONCEPT
C++20 std::span<float> (or std::span<const float>) is a lightweight non-owning view consisting solely of a pointer and a length (16 bytes total). It works seamlessly over std::vector, raw heap arrays, or sub-slices via subspan(offset, count).

Example:
  #include <span>
  float sum_slice(std::span<const float> view) {
      float s = 0.0f;
      for (float v : view) s += v;
      return s;
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement std::span<float> get_kv_row_view(std::vector<float>& kv_cache, size_t token_idx, size_t head_dim) returning a mutable view of row token_idx, and float dot_spans(std::span<const float> a, std::span<const float> b) computing the inner product of two equal-length views.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_16.cpp -o ex_16 && ./ex_16

5. HARDWARE & MEMORY HINT
Pass std::span by value—it is only two 64-bit registers (pointer + size), avoiding an extra pointer indirection compared to const std::vector<float>&.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <span>
#include <vector>

std::span<float> get_kv_row_view(std::vector<float>& kv_cache,
                                 size_t token_idx, size_t head_dim) {
    // TODO: Your implementation here
    return {};
}

float dot_spans(std::span<const float> a, std::span<const float> b) {
    // TODO: Your implementation here
    return 0.0f;
}

int main() {
    std::vector<float> k_cache(10 * 4, 0.0f); // Max 10 tokens, head_dim = 4
    auto row2 = get_kv_row_view(k_cache, 2, 4);
    row2[0] = 1.0f; row2[1] = 2.0f; row2[2] = 3.0f; row2[3] = 4.0f;
    assert(k_cache[2 * 4 + 3] == 4.0f); // Mutated in place!

    std::vector<float> q = {1.0f, 1.0f, 1.0f, 1.0f};
    assert(std::fabs(dot_spans(q, row2) - 10.0f) < 1e-5f);
    std::cout << "Ex 16 Passed!\n";
    return 0;
}
