/*
================================================================================
Exercise 08: Catching Buffer Overflows with AddressSanitizer (ASan)
================================================================================

1. AI SYSTEMS CONTEXT
Off-by-one indexing bugs in custom C++ kernels silently corrupt adjacent tensor weights or cause random crashes hours into training. AddressSanitizer instruments every memory access with shadow-memory checks to catch out-of-bounds reads/writes immediately.

2. C++ CRASH-COURSE CONCEPT
Unlike Python, C++ performs zero bounds checking on raw pointers or std::vector::operator[]. Accessing buf[n] on an n-element array is Undefined Behavior (UB). Compiling with -fsanitize=address -g inserts redzones around every heap and stack buffer and prints exact line numbers on violation.

Example:
  int* arr = new int[4];
  // arr[4] = 10; // ASan ERROR: heap-buffer-overflow WRITE of size 4!
  delete[] arr;

3. PROBLEM STATEMENT & TECHNICAL SPEC
The starter code contains a buggy 1D causal convolution kernel (conv1d_causal) that writes past the end of output and leaks a temporary scratch buffer. Fix both the out-of-bounds memory access and the heap leak so the program passes cleanly under ASan.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O1 -g -Wall -Wextra -fsanitize=address module_01/ex_08.cpp -o ex_08 && ./ex_08

5. HARDWARE & MEMORY HINT
Run the unmodified starter code first to observe ASan's redzone diagnostic output, then fix the loop bound and add delete[] padded;.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>

// BUGGY FUNCTION: Fix memory overflow and heap leak!
void conv1d_causal(const float* input, const float* kernel, float* output,
                   size_t seq_len, size_t kernel_size) {
    float* padded = new float[seq_len + kernel_size - 1];
    for (size_t i = 0; i < kernel_size - 1; ++i) padded[i] = 0.0f;
    for (size_t i = 0; i < seq_len; ++i) padded[kernel_size - 1 + i] = input[i];

    // Bug 1: Loop runs up to <= seq_len instead of < seq_len
    for (size_t t = 0; t <= seq_len; ++t) {
        float acc = 0.0f;
        for (size_t k = 0; k < kernel_size; ++k) {
            acc += padded[t + k] * kernel[k];
        }
        output[t] = acc;
    }
    // Bug 2: Missing delete[] padded;
}

int main() {
    float in[4] = {1.0f, 2.0f, 3.0f, 4.0f};
    float kern[2] = {0.5f, 1.0f};
    float* out = new float[4];

    conv1d_causal(in, kern, out, 4, 2);

    assert(out[0] == 1.0f && out[1] == 2.5f && out[2] == 4.0f && out[3] == 5.5f);
    delete[] out;
    std::cout << "Ex 08 Passed cleanly under ASan!\n";
    return 0;
}
