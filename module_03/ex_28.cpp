/*
================================================================================
Exercise 28: Portable SIMD Vectorization with Compiler Hints & Intrinsics
================================================================================

1. AI SYSTEMS CONTEXT
CPU inference engines like llama.cpp dispatch architecture-specific SIMD kernels (AVX2 on x86_64, NEON on ARM64) while maintaining a clean scalar/auto-vectorized fallback for portability.

2. C++ CRASH-COURSE CONCEPT
On x86_64 with -mavx2 -mfma, <immintrin.h> exposes 256-bit __m256 registers holding 8 floats simultaneously. Using #if defined(__AVX2__) lets you write an explicit AVX2 path with a portable scalar fallback so your code compiles on both x86 and Apple Silicon/ARM.

Example:
  #if defined(__AVX2__)
  #include <immintrin.h>
  __m256 va = _mm256_loadu_ps(a + i); // Load 8 floats
  __m256 vb = _mm256_loadu_ps(b + i);
  __m256 vc = _mm256_add_ps(va, vb);  // 8 float additions in 1 instruction
  #endif

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void vec_mul_add_simd(const float* a, const float* b, const float* c, float* out, size_t n) computing out[i] = a[i] * b[i] + c[i] using AVX2 intrinsics when __AVX2__ is defined and an unrolled scalar fallback otherwise (and for the tail elements).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_03/ex_28.cpp -o ex_28 && ./ex_28

5. HARDWARE & MEMORY HINT
Use _mm256_loadu_ps (unaligned load) rather than _mm256_load_ps unless alignment is guaranteed—on modern CPUs, unaligned loads have zero penalty when the address doesn't cross a 64-byte cache-line boundary, whereas aligned loads segfault on unaligned pointers.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

#if defined(__AVX2__)
#include <immintrin.h>
#endif

void vec_mul_add_simd(const float* a, const float* b, const float* c,
                      float* out, size_t n) {
    size_t i = 0;
#if defined(__AVX2__)
    // TODO: Process 8 floats per iteration using _mm256_loadu_ps, _mm256_mul_ps,
    // _mm256_add_ps, _mm256_storeu_ps
#endif
    for (; i < n; ++i) {
        out[i] = a[i] * b[i] + c[i];
    }
}

int main() {
    std::vector<float> a(103, 2.0f), b(103, 3.0f), c(103, 1.5f), out(103, 0.0f);
    vec_mul_add_simd(a.data(), b.data(), c.data(), out.data(), out.size());
    for (float v : out) assert(std::fabs(v - 7.5f) < 1e-5f);
    std::cout << "Ex 28 Passed!\n";
    return 0;
}
