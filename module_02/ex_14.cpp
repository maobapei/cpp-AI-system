/*
================================================================================
Exercise 14: Exclusive Ownership with std::unique_ptr<float[]>
================================================================================

1. AI SYSTEMS CONTEXT
Writing manual destructors and Rule-of-Five boilerplate for every model component is error-prone. Modern C++ engines follow the 'Rule of Zero' by delegating heap ownership to smart pointers like std::unique_ptr.

2. C++ CRASH-COURSE CONCEPT
std::unique_ptr<float[]> wraps a raw heap array with zero runtime memory overhead (same 8 bytes as a raw pointer), automatically invokes delete[] on destruction, forbids accidental copies, and supports std::move out of the box.

Example:
  #include <memory>
  auto buf = std::make_unique<float[]>(256); // Zero-initialized heap array
  buf[0] = 1.5f;
  float* raw = buf.get();                    // Borrow raw pointer for C kernels

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement struct LinearLayer storing in_features, out_features, and std::unique_ptr<float[]> weights. Implement factory function LinearLayer make_linear(size_t in_f, size_t out_f, float init_val) and void linear_forward(const LinearLayer& layer, const float* x, float* y) computing y = W * x.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_14.cpp -o ex_14 && ./ex_14

5. HARDWARE & MEMORY HINT
Notice that LinearLayer needs no custom destructor, copy constructor, or move constructor—the compiler generates optimal move operations automatically via the Rule of Zero.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>

struct LinearLayer {
    size_t in_features = 0;
    size_t out_features = 0;
    std::unique_ptr<float[]> weights; // [out_features, in_features]
};

LinearLayer make_linear(size_t in_f, size_t out_f, float init_val) {
    // TODO: Your implementation here
    return {};
}

void linear_forward(const LinearLayer& layer, const float* x, float* y) {
    // TODO: Compute y[o] = sum_i(weights[o * in_f + i] * x[i])
}

int main() {
    auto fc = make_linear(3, 2, 0.5f);
    assert(fc.weights != nullptr);
    float x[3] = {2.0f, 4.0f, 6.0f};
    float y[2] = {0.0f, 0.0f};
    linear_forward(fc, x, y);
    assert(std::fabs(y[0] - 6.0f) < 1e-5f && std::fabs(y[1] - 6.0f) < 1e-5f);
    std::cout << "Ex 14 Passed!\n";
    return 0;
}
