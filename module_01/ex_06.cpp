/*
================================================================================
Exercise 06: 2D Row-Major Tensor Flattening & Transpose
================================================================================

1. AI SYSTEMS CONTEXT
Hardware memory is strictly 1-dimensional. PyTorch, NumPy, and GGML represent 2D matrices in contiguous row-major storage, requiring explicit stride arithmetic during matrix transposes (e.g., transposing Key matrices in attention).

2. C++ CRASH-COURSE CONCEPT
In row-major layout for a matrix of shape [rows, cols], element (r, c) resides at flat 1D offset r * cols + c. Transposing into shape [cols, rows] places that same value at flat offset c * rows + r.

Example:
  // Element (r, c) in [R, C] -> Element (c, r) in [C, R]
  size_t src_idx = r * cols + c;
  size_t dst_idx = c * rows + r;
  dst[dst_idx] = src[src_idx];

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void transpose_2d(const float* src, float* dst, size_t rows, size_t cols).
Assume src and dst are non-overlapping buffers of size rows * cols.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_06.cpp -o ex_06 && ./ex_06

5. HARDWARE & MEMORY HINT
Notice that reading src sequentially along rows causes strided jumps of rows * 4 bytes when writing to dst—a classic cause of cache misses on large matrices.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

void transpose_2d(const float* src, float* dst, size_t rows, size_t cols) {
    // TODO: Your implementation here
}

int main() {
    // 2x3 matrix -> 3x2 matrix
    std::vector<float> A = {1, 2, 3,
                            4, 5, 6};
    std::vector<float> AT(6, 0.0f);
    transpose_2d(A.data(), AT.data(), 2, 3);
    std::vector<float> expected = {1, 4,
                                   2, 5,
                                   3, 6};
    assert(AT == expected);
    std::cout << "Ex 06 Passed!\n";
    return 0;
}
