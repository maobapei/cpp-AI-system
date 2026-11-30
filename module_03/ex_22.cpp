/*
================================================================================
Exercise 22: Cache-Line Alignment with alignas(64) & std::aligned_alloc
================================================================================

1. AI SYSTEMS CONTEXT
AVX-512 and AVX2 SIMD load instructions achieve peak throughput when tensor buffers begin on a 64-byte cache-line boundary. Unaligned buffers split loads across two cache lines, penalizing memory-bound LLM decoding.

2. C++ CRASH-COURSE CONCEPT
alignas(64) forces stack or struct variables onto a 64-byte address boundary. For dynamic heap memory, C++17 provides std::aligned_alloc(alignment, byte_size), where byte_size must be a multiple of alignment, and memory is freed via std::free.

Example:
  #include <cstdlib>
  // Allocate 1024 bytes aligned to 64-byte boundary
  float* ptr = static_cast<float*>(std::aligned_alloc(64, 1024));
  std::free(ptr);

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement bool is_aligned(const void* ptr, size_t alignment) using reinterpret_cast<uintptr_t>, and float* alloc_aligned_floats(size_t num_floats, size_t alignment) rounding the byte size up to the next multiple of alignment before calling std::aligned_alloc.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_03/ex_22.cpp -o ex_22 && ./ex_22

5. HARDWARE & MEMORY HINT
Round raw_bytes up to a power-of-two alignment with the bit trick (raw_bytes + alignment - 1) & ~(alignment - 1).
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>

bool is_aligned(const void* ptr, size_t alignment) {
    // TODO: Check if reinterpret_cast<uintptr_t>(ptr) % alignment == 0
    return false;
}

float* alloc_aligned_floats(size_t num_floats, size_t alignment) {
    // TODO: Round up byte size to multiple of alignment, call std::aligned_alloc
    return nullptr;
}

int main() {
    alignas(64) float stack_vec[16] = {0};
    assert(is_aligned(stack_vec, 64));

    float* heap_vec = alloc_aligned_floats(17, 64); // 68B -> rounded up to 128B
    assert(heap_vec != nullptr);
    assert(is_aligned(heap_vec, 64));
    heap_vec[16] = 3.14f;
    std::free(heap_vec);
    std::cout << "Ex 22 Passed!\n";
    return 0;
}
