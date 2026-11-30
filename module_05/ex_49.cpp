/*
================================================================================
Exercise 49: Zero-Copy Python ctypes Interop with NumPy Buffers
================================================================================

1. AI SYSTEMS CONTEXT
PyTorch custom C++ extensions and llama-cpp-python pass NumPy/PyTorch tensor memory pointers directly to C++ shared libraries with zero serialization or copying.

2. C++ CRASH-COURSE CONCEPT
In Python, arr.ctypes.data_as(ctypes.POINTER(ctypes.c_float)) extracts the raw 64-bit virtual address of a contiguous float32 NumPy array in O(1) time. On the C++ side, the extern "C" function reads and writes that exact NumPy buffer in place.

Example (Python caller):
  import ctypes, numpy as np
  lib = ctypes.CDLL("./libgemv.so")
  lib.c_abi_gemv.argtypes = [ctypes.POINTER(ctypes.c_float), ctypes.POINTER(ctypes.c_float),
                             ctypes.POINTER(ctypes.c_float), ctypes.c_size_t, ctypes.c_size_t]
  lib.c_abi_gemv(W_ptr, x_ptr, y_ptr, rows, cols)

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement extern "C" void c_abi_gemv(const float* W, const float* x, float* y, size_t rows, size_t cols) computing y = W * x over raw C buffers. Test it via main() (and optionally compile as a .so to call from Python ctypes!).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -fPIC -Wall -Wextra -fsanitize=address module_05/ex_49.cpp -o ex_49 && ./ex_49

5. HARDWARE & MEMORY HINT
Always check arr.flags['C_CONTIGUOUS'] and arr.dtype == np.float32 in Python before passing data pointers to C++, otherwise strided NumPy slices will produce silent wrong results.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

extern "C" {

void c_abi_gemv(const float* W, const float* x, float* y,
                size_t rows, size_t cols) {
    // TODO: Compute y[r] = dot(W + r * cols, x)
}

} // extern "C"

#ifndef NO_MAIN
int main() {
    // Simulate contiguous NumPy arrays: W (3x4), x (4,), y (3,)
    std::vector<float> W = {
        1, 2, 3, 4,
        5, 6, 7, 8,
        -1, -2, -3, -4
    };
    std::vector<float> x = {1, 1, 1, 1};
    std::vector<float> y(3, 0.0f);

    c_abi_gemv(W.data(), x.data(), y.data(), 3, 4);
    assert(std::fabs(y[0] - 10.0f) < 1e-5f);
    assert(std::fabs(y[1] - 26.0f) < 1e-5f);
    assert(std::fabs(y[2] + 10.0f) < 1e-5f);
    std::cout << "Ex 49 Passed! Ready for Python ctypes zero-copy calls.\n";
    return 0;
}
#endif
