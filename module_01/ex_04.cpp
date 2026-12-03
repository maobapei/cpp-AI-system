/*
================================================================================
Exercise 04: Stack vs. Heap Allocation & Manual Weight Buffer Lifecycle
================================================================================

1. AI SYSTEMS CONTEXT
Thread stacks on Linux default to 8 MiB—allocating even a modest 4096x4096 FP32 weight matrix (64 MiB) on the stack triggers an immediate segmentation fault (stack overflow). Model weights must live on the heap.

2. C++ CRASH-COURSE CONCEPT
Local variables reside on the Stack and vanish when a function returns. Heap memory is requested explicitly from the OS allocator using new T[count] and persists until freed with delete[] ptr. Every new[] must pair with exactly one delete[]—never plain delete—to prevent memory leaks.

Example:
  float* weights = new float[1024]; // Allocated on Heap
  weights[0] = 0.5f;
  delete[] weights;                 // Must match new[] with delete[]
  weights = nullptr;                // Prevent dangling pointer reuse

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement float* create_filled_buffer(size_t count, float init_val) that allocates a heap array of count floats initialized to init_val (return nullptr if count == 0), and void destroy_buffer(float*& ptr) that frees the array and sets the caller's pointer to nullptr via pointer-by-reference (float*&).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_04.cpp -o ex_04 && ./ex_04

5. HARDWARE & MEMORY HINT
AddressSanitizer's built-in LeakSanitizer hooks operator new[] and operator delete[]; if you forget delete[], ASan will abort on exit with a stack trace of the leaked allocation.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>

float* create_filled_buffer(size_t count, float init_val) {
    // TODO: Your implementation here
    if (count == 0) 
    return nullptr;
    float* buf = new float[count];
    for (size_t i = 0; i < count; ++i) {
      buf[i] = init_val;
    }
    return buf; 
}

void destroy_buffer(float*& ptr) {
    // TODO: Your implementation here
    delete[] ptr;
    ptr = nullptr;
}

int main() {
    float* w = create_filled_buffer(1000000, 0.25f); // 4 MB on Heap
    assert(w != nullptr);
    assert(w[0] == 0.25f && w[999999] == 0.25f);
    destroy_buffer(w);
    assert(w == nullptr);
    destroy_buffer(w); // Double-destroy must be safe because w is nullptr
    std::cout << "Ex 04 Passed with zero ASan leaks!\n";
    return 0;
}
