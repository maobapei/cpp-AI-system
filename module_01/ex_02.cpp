/*
================================================================================
Exercise 02: Pass-by-Value vs. Const Reference in Activation Functions
================================================================================

1. AI SYSTEMS CONTEXT
Passing large activation tensors by value in C++ triggers deep memory copies that saturate DRAM bandwidth. Production tensor libraries like PyTorch ATen pass read-only buffers by const reference and output buffers by mutable reference.

2. C++ CRASH-COURSE CONCEPT
By default, C++ copies function arguments onto the stack (pass-by-value). Appending & creates a reference—an alias to the caller's existing memory with zero copy overhead. Prefixing with const (const std::vector<float>&) lets the compiler enforce read-only access while eliminating copies.

Example:
  #include <vector>
  void scale_inplace(std::vector<float>& dst, const std::vector<float>& src, float alpha) {
      for (size_t i = 0; i < src.size(); ++i) dst[i] = src[i] * alpha;
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void silu_forward(const std::vector<float>& input, std::vector<float>& output) computing SiLU(x) = x / (1.0f + std::exp(-x)) element-wise, and float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b) returning the maximum |a[i] - b[i]| for numerical verification. Resize output to match input.size().

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_02.cpp -o ex_02 && ./ex_02

5. HARDWARE & MEMORY HINT
Calling output.resize(input.size()) allocates contiguous heap memory once before the loop, avoiding repeated dynamic reallocations during element writes.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

void silu_forward(const std::vector<float>& input, std::vector<float>& output) {
    // TODO: Your implementation here
    output.resize(input.size());
    for (size_t i = 0; i < input.size(); ++i) {
        float x = input[i];
        output[i] = x / (1.0f + std::exp(-x));
    }
}

float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b) {
    // TODO: Your implementation here
    float max_val = 0.0f;
    for (size_t i = 0; i < a.size(); ++i) {
        float diff = std::abs(a[i] - b[i]);
        max_val = std::max(max_val, diff);
    }
    return max_val;
}

int main() {
    std::vector<float> x = {-2.0f, 0.0f, 2.0f};
    std::vector<float> y;
    silu_forward(x, y);
    std::vector<float> expected = {-0.2384058f, 0.0f, 1.7615942f};
    assert(y.size() == 3);
    assert(max_abs_diff(y, expected) < 1e-5f);
    std::cout << "Ex 02 Passed!\n";
    return 0;
}
