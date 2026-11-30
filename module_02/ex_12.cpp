/*
================================================================================
Exercise 12: Deep Copy Semantics (Copy Constructor & Copy Assignment)
================================================================================

1. AI SYSTEMS CONTEXT
When implementing tensor.clone() or branching beam-search hypotheses in LLM decoding, you need an independent deep copy of a tensor buffer so mutating one branch does not corrupt another.

2. C++ CRASH-COURSE CONCEPT
Whenever a class manages raw resources, you must define how copying allocates fresh heap memory and copies elements. In Copy Assignment (operator=), always guard against self-assignment (if (this == &other) return *this;) before freeing existing memory.

Example:
  Buffer(const Buffer& other) : n_(other.n_), ptr_(new float[other.n_]) {
      std::copy(other.ptr_, other.ptr_ + n_, ptr_);
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Extend Tensor1D with a deep Copy Constructor Tensor1D(const Tensor1D& other) and deep Copy Assignment Operator Tensor1D& operator=(const Tensor1D& other). Ensure modifying the clone leaves the original untouched and self-assignment a = a works safely.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_12.cpp -o ex_12 && ./ex_12

5. HARDWARE & MEMORY HINT
Allocate the new buffer before deleting this->data_ in operator=; if new[] throws std::bad_alloc, the original object remains intact.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>

class Tensor1D {
    size_t n_ = 0;
    float* data_ = nullptr;

public:
    explicit Tensor1D(size_t n, float val = 0.0f)
        : n_(n), data_(n ? new float[n] : nullptr) {
        std::fill(data_, data_ + n, val);
    }

    ~Tensor1D() { delete[] data_; }

    Tensor1D(const Tensor1D& other) {
        // TODO: Deep copy constructor
    }

    Tensor1D& operator=(const Tensor1D& other) {
        // TODO: Deep copy assignment (handle self-assignment!)
        return *this;
    }

    float& operator[](size_t i) { return data_[i]; }
    const float* data() const { return data_; }
    size_t size() const { return n_; }
};

int main() {
    Tensor1D a(4, 3.0f);
    Tensor1D b = a; // Calls Copy Constructor
    b[0] = 99.0f;
    assert(a[0] == 3.0f && b[0] == 99.0f);
    assert(a.data() != b.data());

    Tensor1D c(2, 1.0f);
    c = a; // Calls Copy Assignment
    assert(c.size() == 4 && c[1] == 3.0f);
    c = c; // Self-assignment safety
    assert(c[1] == 3.0f);
    std::cout << "Ex 12 Passed!\n";
    return 0;
}
