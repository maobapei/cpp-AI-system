/*
================================================================================
Exercise 48: Exporting a C++ Inference Kernel with extern "C" (C-ABI)
================================================================================

1. AI SYSTEMS CONTEXT
C++ compilers mangle function names (e.g., _Z11gemv_kernelPKfS0_Pfmm) to encode namespaces and parameter types, making them impossible to look up directly from Python ctypes, Rust, or Go. Wrapping entry points in extern "C" disables name mangling and enforces the stable C ABI.

2. C++ CRASH-COURSE CONCEPT
Inside extern "C" { ... }, functions use unmangled C symbol names and pass plain C types (float*, int32_t, size_t). You can still use full modern C++ (templates, SIMD, std::thread) inside the function body!

Example:
  extern "C" {
      void my_kernel(const float* in, float* out, size_t n) {
          for (size_t i = 0; i < n; ++i) out[i] = in[i] * 2.0f;
      }
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement an extern "C" function void c_abi_silu_mul(const float* gate, const float* up, float* out, size_t n) computing SwiGLU's element-wise product out[i] = SiLU(gate[i]) * up[i], plus a self-test main() verifying the C-ABI entry point.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -fPIC -Wall -Wextra -fsanitize=address module_05/ex_48.cpp -o ex_48 && ./ex_48

5. HARDWARE & MEMORY HINT
To compile this file into a shared library instead of an executable, pass -shared -DNO_MAIN: g++ -std=c++20 -O3 -fPIC -shared -DNO_MAIN module_05/ex_48.cpp -o libswiglu.so.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

extern "C" {

void c_abi_silu_mul(const float* gate, const float* up, float* out, size_t n) {
    // TODO: Compute out[i] = (gate[i] / (1.0f + std::exp(-gate[i]))) * up[i]
}

} // extern "C"

#ifndef NO_MAIN
int main() {
    std::vector<float> gate = {0.0f, 2.0f};
    std::vector<float> up   = {5.0f, 3.0f};
    std::vector<float> out(2, 0.0f);

    c_abi_silu_mul(gate.data(), up.data(), out.data(), 2);
    assert(std::fabs(out[0] - 0.0f) < 1e-5f);
    float expected1 = (2.0f / (1.0f + std::exp(-2.0f))) * 3.0f;
    assert(std::fabs(out[1] - expected1) < 1e-5f);
    std::cout << "Ex 48 Passed! C-ABI symbol exported cleanly.\n";
    return 0;
}
#endif
