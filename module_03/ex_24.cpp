/*
================================================================================
Exercise 24: Eliminating Pointer Aliasing with __restrict__
================================================================================

1. AI SYSTEMS CONTEXT
When fusing residual additions and element-wise scaling (out[i] = a[i] + scale * b[i]), C++ compilers conservatively assume out might overlap with a or b in memory, forcing scalar load-store serialization instead of SIMD vectorization.

2. C++ CRASH-COURSE CONCEPT
Pointer aliasing occurs when two pointers can refer to overlapping memory addresses. Adding the compiler extension __restrict__ (supported by GCC, Clang, and MSVC) promises the optimizer that for the lifetime of that pointer, no other pointer accesses its memory region.

Example:
  void fused_add(const float* __restrict__ a, const float* __restrict__ b,
                 float* __restrict__ out, size_t n) {
      for (size_t i = 0; i < n; ++i) out[i] = a[i] + b[i];
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void residual_add_scale(const float* __restrict__ residual, const float* __restrict__ delta, float* __restrict__ out, float alpha, size_t n) computing out[i] = residual[i] + alpha * delta[i].

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_03/ex_24.cpp -o ex_24 && ./ex_24

5. HARDWARE & MEMORY HINT
Never pass the same pointer as both residual and out to a __restrict__ function—violating the non-aliasing contract causes silent vector register corruption.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

void residual_add_scale(const float* __restrict__ residual,
                        const float* __restrict__ delta,
                        float* __restrict__ out, float alpha, size_t n) {
    // TODO: Your implementation here
}

int main() {
    size_t n = 1024;
    std::vector<float> r(n, 2.0f), d(n, 3.0f), out(n, 0.0f);
    residual_add_scale(r.data(), d.data(), out.data(), 0.5f, n);
    assert(std::fabs(out[0] - 3.5f) < 1e-5f && std::fabs(out[1023] - 3.5f) < 1e-5f);
    std::cout << "Ex 24 Passed!\n";
    return 0;
}
