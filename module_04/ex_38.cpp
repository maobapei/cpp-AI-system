/*
================================================================================
Exercise 38: Generic Tensor Kernels via Function Templates
================================================================================

1. AI SYSTEMS CONTEXT
Inference engines must support float, double, int32_t, and uint8_t buffers without duplicating identical element-wise boilerplate across types.

2. C++ CRASH-COURSE CONCEPT
A function template (template <typename T>) generates type-specialized machine code at compile time for every type T it is instantiated with, achieving full compile-time optimization with zero virtual-dispatch overhead.

Example:
  template <typename T>
  T array_max(const T* data, size_t n) {
      T best = data[0];
      for (size_t i = 1; i < n; ++i) if (data[i] > best) best = data[i];
      return best;
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement two function templates: template <typename T> size_t argmax(const T* logits, size_t n) (for greedy LLM token sampling) and template <typename T> void clamp_tensor(T* data, size_t n, T lo, T hi).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_38.cpp -o ex_38 && ./ex_38

5. HARDWARE & MEMORY HINT
Using strict greater-than (logits[i] > best_val) preserves deterministic first-index tie-breaking when two tokens share identical logit scores.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

template <typename T>
size_t argmax(const T* logits, size_t n) {
    // TODO: Return index of maximum element (assume n > 0)
    return 0;
}

template <typename T>
void clamp_tensor(T* data, size_t n, T lo, T hi) {
    // TODO: Clamp each element to [lo, hi]
}

int main() {
    std::vector<float> f_logits = {-1.2f, 4.8f, 3.1f, 4.8f};
    assert(argmax(f_logits.data(), f_logits.size()) == 1); // First max tie-break

    std::vector<int32_t> i_vals = {-50, 10, 300};
    clamp_tensor(i_vals.data(), i_vals.size(), -128, 127);
    assert(i_vals[0] == -50 && i_vals[1] == 10 && i_vals[2] == 127);
    std::cout << "Ex 38 Passed!\n";
    return 0;
}
