/*
================================================================================
Exercise 29: Cache-Tiled Transpose for Attention Key Caching
================================================================================

1. AI SYSTEMS CONTEXT
In Exercise 06, naive matrix transpose suffered severe L1 cache thrashing when writing strided columns. Processing the matrix in small TILE x TILE blocks (e.g., 16x16) ensures both the source tile and destination tile stay resident in L1 cache simultaneously.

2. C++ CRASH-COURSE CONCEPT
Cache tiling (blocking) partitions outer loops into steps of TILE and runs inner loops over [ii, min(ii + TILE, rows)) and [jj, min(jj + TILE, cols)). A 16x16 FP32 tile occupies only 1 KiB, fitting effortlessly inside a 32 KiB L1 cache.

Example:
  constexpr size_t TILE = 16;
  for (size_t ii = 0; ii < rows; ii += TILE)
      for (size_t jj = 0; jj < cols; jj += TILE)
          for (size_t i = ii; i < std::min(ii + TILE, rows); ++i)
              for (size_t j = jj; j < std::min(jj + TILE, cols); ++j)
                  dst[j * rows + i] = src[i * cols + j];

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void transpose_tiled(const float* src, float* dst, size_t rows, size_t cols) with TILE = 16, handling arbitrary non-square dimensions that are not multiples of 16.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_03/ex_29.cpp -o ex_29 && ./ex_29

5. HARDWARE & MEMORY HINT
Tiling is the exact same principle used in GPU shared-memory matrix transpose kernels to avoid DRAM bank conflicts and non-coalesced global writes.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

void transpose_tiled(const float* src, float* dst, size_t rows, size_t cols) {
    // TODO: Your implementation here
}

int main() {
    size_t R = 37, C = 53; // Prime dimensions to test tile boundary edges
    std::vector<float> A(R * C), AT(C * R, 0.0f);
    for (size_t i = 0; i < A.size(); ++i) A[i] = static_cast<float>(i);

    transpose_tiled(A.data(), AT.data(), R, C);
    for (size_t r = 0; r < R; ++r)
        for (size_t c = 0; c < C; ++c)
            assert(AT[c * R + r] == A[r * C + c]);
    std::cout << "Ex 29 Passed!\n";
    return 0;
}
