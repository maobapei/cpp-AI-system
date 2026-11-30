/*
================================================================================
Exercise 11: RAII Constructors & Destructors in ScopedTensor
================================================================================

1. AI SYSTEMS CONTEXT
In Module 1, forgetting to call free_mem() leaked memory. Production ML frameworks rely on RAII (Resource Acquisition Is Initialization) so temporary activations are freed automatically the instant execution leaves a layer scope.

2. C++ CRASH-COURSE CONCEPT
A class encapsulates private data and runs a Constructor (ClassName(...)) automatically upon creation and a Destructor (~ClassName()) automatically when the object goes out of scope—even if an exception is thrown.

Example:
  class ScopedBuf {
      float* ptr_;
  public:
      explicit ScopedBuf(size_t n) : ptr_(new float[n]()) {} // Member initializer list
      ~ScopedBuf() { delete[] ptr_; }                        // Guaranteed cleanup
  };

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement class ScopedTensor managing a heap array of rows * cols floats. Provide constructor ScopedTensor(size_t rows, size_t cols), destructor ~ScopedTensor(), float& at(size_t r, size_t c), float at(size_t r, size_t c) const, and accessors rows(), cols(), numel(). Delete copy constructor and copy assignment (= delete) for now to prevent double-free.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_11.cpp -o ex_11 && ./ex_11

5. HARDWARE & MEMORY HINT
Without = delete on the copy constructor, C++ auto-generates a shallow pointer copy, causing two destructors to delete[] the same address (double-free crash).
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>

class ScopedTensor {
    size_t rows_ = 0;
    size_t cols_ = 0;
    float* data_ = nullptr;

public:
    ScopedTensor(size_t rows, size_t cols) {
        // TODO: Your implementation here
    }

    ~ScopedTensor() {
        // TODO: Your implementation here
    }

    ScopedTensor(const ScopedTensor&) = delete;
    ScopedTensor& operator=(const ScopedTensor&) = delete;

    float& at(size_t r, size_t c) {
        // TODO: Your implementation here
        return data_[0];
    }

    float at(size_t r, size_t c) const {
        // TODO: Your implementation here
        return 0.0f;
    }

    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }
    size_t numel() const { return rows_ * cols_; }
};

int main() {
    {
        ScopedTensor t(16, 32);
        assert(t.numel() == 512);
        t.at(3, 7) = 9.25f;
        assert(t.at(3, 7) == 9.25f);
    } // Destructor runs automatically here!
    std::cout << "Ex 11 Passed with zero leaks!\n";
    return 0;
}
