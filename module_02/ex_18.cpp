/*
================================================================================
Exercise 18: Strided 2D Matrix Sub-View (Zero-Copy Slicing)
================================================================================

1. AI SYSTEMS CONTEXT
When fusing Q, K, and V projections into a single [seq_len, 3 * hidden_dim] matrix multiplication, slicing out Q, K, and V requires a strided view because each row's Q slice is separated from the next row's Q slice by 3 * hidden_dim elements.

2. C++ CRASH-COURSE CONCEPT
A strided tensor view stores a base pointer data, logical dimensions (rows, cols), and physical row stride stride (elements between consecutive row starts). Element (r, c) is located at data[r * stride + c].

Example:
  struct MatrixView {
      float* data; size_t rows, cols, stride;
      float& operator()(size_t r, size_t c) { return data[r * stride + c]; }
  };

3. PROBLEM STATEMENT & TECHNICAL SPEC
Complete struct MatrixView with operator()(size_t r, size_t c) and method MatrixView slice_cols(size_t col_start, size_t num_cols) const that returns a zero-copy view over columns [col_start, col_start + num_cols) preserving the parent's row stride.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_18.cpp -o ex_18 && ./ex_18

5. HARDWARE & MEMORY HINT
A tensor view is contiguous in memory if and only if stride == cols; PyTorch's .is_contiguous() checks this exact invariant before launching vectorized kernels.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

struct MatrixView {
    float* data = nullptr;
    size_t rows = 0;
    size_t cols = 0;
    size_t stride = 0;

    float& operator()(size_t r, size_t c) {
        // TODO: Your implementation here
        return data[0];
    }

    MatrixView slice_cols(size_t col_start, size_t num_cols) const {
        // TODO: Your implementation here
        return {};
    }
};

int main() {
    // Fused QKV buffer: 2 tokens x 6 floats (Q=2, K=2, V=2)
    std::vector<float> qkv = {
        1, 2,   10, 20,   100, 200,
        3, 4,   30, 40,   300, 400
    };
    MatrixView full{qkv.data(), 2, 6, 6};
    MatrixView K = full.slice_cols(2, 2);

    assert(K.rows == 2 && K.cols == 2 && K.stride == 6);
    assert(K(0, 0) == 10.0f && K(1, 1) == 40.0f);
    K(1, 0) = 99.0f;
    assert(qkv[1 * 6 + 2] == 99.0f);
    std::cout << "Ex 18 Passed!\n";
    return 0;
}
