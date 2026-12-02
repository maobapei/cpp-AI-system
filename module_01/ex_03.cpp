/*
================================================================================
Exercise 03: Raw Pointers & Memory Addresses in In-Place ReLU
================================================================================

1. AI SYSTEMS CONTEXT
At the kernel boundary (CUDA host wrappers, CBLAS, or GGML compute graphs), tensors are passed as raw base pointers (float*) paired with an element count rather than high-level containers.

2. C++ CRASH-COURSE CONCEPT
A pointer (float* ptr) stores a 64-bit virtual memory address. The address-of operator (&x) retrieves a variable's address, while the dereference operator (*ptr) reads or writes the value at that address. Indexing ptr[i] is syntactic sugar for *(ptr + i), automatically scaling by sizeof(float) (4 bytes).

Example:
  float val = -3.5f;
  float* ptr = &val;             // ptr holds address of val
  if (*ptr < 0.0f) *ptr = 0.0f;  // Modifies val directly via memory address

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void relu_inplace_ptr(float* data, size_t n) using raw pointer dereferencing/indexing. Guard against data == nullptr or n == 0 safely without crashing. Also implement size_t byte_distance(const float* start, const float* end) returning the exact byte offset between two pointers into the same array.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_03.cpp -o ex_03 && ./ex_03

5. HARDWARE & MEMORY HINT
Subtracting two const float* pointers (end - start) yields the count of float elements between them, not bytes. Multiply by sizeof(float) or cast to const char* to get raw byte distance.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>

void relu_inplace_ptr(float* data, size_t n) {
    // TODO: Your implementation here
    if (data == nullptr || n == 0) {
      return;
    }
    for (size_t i = 0; i < n; ++i) {
      if (*(data + i) < 0.0f) {
        *(data + i) = 0.0f;
      }
    }
}

size_t byte_distance(const float* start, const float* end) {
    // TODO: Your implementation here
    if (start == nullptr || end == nullptr || end < start){
    return 0;
    }
    return static_cast<size_t>(end - start) * sizeof(float);
}

int main() {
    float buf[4] = {-1.5f, 0.0f, 2.5f, -0.1f};
    relu_inplace_ptr(nullptr, 4); // Must not crash
    relu_inplace_ptr(buf, 4);
    assert(buf[0] == 0.0f && buf[1] == 0.0f && buf[2] == 2.5f && buf[3] == 0.0f);
    assert(byte_distance(&buf[0], &buf[3]) == 12);
    std::cout << "Ex 03 Passed!\n";
    return 0;
}
