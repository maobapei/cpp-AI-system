/*
================================================================================
Exercise 09: Building a Dynamic FloatBuffer Struct
================================================================================

1. AI SYSTEMS CONTEXT
Raw pointers alone do not carry their allocated length. Bundling a heap pointer with its capacity inside a lightweight struct is the foundational building block of every tensor container.

2. C++ CRASH-COURSE CONCEPT
A C++ struct groups related data fields and member functions together under public access by default. Inside member functions, this->field (or simply field) accesses the struct instance's own members.

Example:
  struct Buffer {
      float* ptr = nullptr;
      size_t len = 0;
      void alloc(size_t n) { ptr = new float[n](); len = n; } // () zero-initializes!
  };

3. PROBLEM STATEMENT & TECHNICAL SPEC
Complete struct FloatBuffer with methods: allocate(size_t n) (frees any existing buffer, allocates n zero-initialized floats), free_mem() (releases memory and resets data = nullptr; size = 0), fill(float v), and sum() const (a const member function that promises not to mutate the struct).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_09.cpp -o ex_09 && ./ex_09

5. HARDWARE & MEMORY HINT
Always call free_mem() at the top of allocate(n) so calling allocate() twice on the same object never overwrites an unfreed heap pointer.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>

struct FloatBuffer {
    float* data = nullptr;
    size_t size = 0;

    void allocate(size_t n) {
        // TODO: Your implementation here
    }

    void free_mem() {
        // TODO: Your implementation here
    }

    void fill(float val) {
        // TODO: Your implementation here
    }

    float sum() const {
        // TODO: Your implementation here
        return 0.0f;
    }
};

int main() {
    FloatBuffer buf;
    buf.allocate(128);
    assert(buf.size == 128 && buf.data[0] == 0.0f);
    buf.fill(0.5f);
    assert(std::fabs(buf.sum() - 64.0f) < 1e-5f);

    buf.allocate(64); // Re-allocating must not leak old 128-element buffer
    assert(buf.size == 64);
    buf.free_mem();
    assert(buf.data == nullptr && buf.size == 0);
    std::cout << "Ex 09 Passed!\n";
    return 0;
}
