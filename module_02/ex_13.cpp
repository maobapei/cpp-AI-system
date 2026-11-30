/*
================================================================================
Exercise 13: Move Semantics & Rule of Five for Zero-Copy Layer Transfer
================================================================================

1. AI SYSTEMS CONTEXT
Passing a 100 MB activation tensor from Layer i to Layer i+1 via deep copy wastes milliseconds per layer. Move semantics transfer ownership of the underlying heap pointer in O(1) time (3 register assignments) with zero memory allocation.

2. C++ CRASH-COURSE CONCEPT
An rvalue reference (Tensor&&) binds to temporary objects or objects explicitly cast with std::move(x). A Move Constructor steals other.data_ and nulls out other.data_ = nullptr so the moved-from destructor becomes a safe no-op. Mark move operations noexcept so standard containers use them.

Example:
  Buffer(Buffer&& other) noexcept : ptr_(other.ptr_), n_(other.n_) {
      other.ptr_ = nullptr; // Steal pointer and leave source empty
      other.n_ = 0;
  }

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement the Move Constructor WeightTensor(WeightTensor&& other) noexcept and Move Assignment WeightTensor& operator=(WeightTensor&& other) noexcept (completing the Rule of Five). Verify that moving preserves the exact heap pointer address while resetting the source tensor's size to 0.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_13.cpp -o ex_13 && ./ex_13

5. HARDWARE & MEMORY HINT
In Move Assignment, check if (this != &other), then delete[] this->data_ before stealing other.data_ so existing memory in the target object is not leaked.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>

class WeightTensor {
    size_t n_ = 0;
    float* data_ = nullptr;

public:
    explicit WeightTensor(size_t n) : n_(n), data_(n ? new float[n]() : nullptr) {}
    ~WeightTensor() { delete[] data_; }

    WeightTensor(const WeightTensor& o)
        : n_(o.n_), data_(o.n_ ? new float[o.n_] : nullptr) {
        std::copy(o.data_, o.data_ + n_, data_);
    }

    WeightTensor& operator=(const WeightTensor& o) {
        if (this != &o) {
            float* tmp = o.n_ ? new float[o.n_] : nullptr;
            std::copy(o.data_, o.data_ + o.n_, tmp);
            delete[] data_;
            data_ = tmp;
            n_ = o.n_;
        }
        return *this;
    }

    WeightTensor(WeightTensor&& other) noexcept {
        // TODO: Move constructor
    }

    WeightTensor& operator=(WeightTensor&& other) noexcept {
        // TODO: Move assignment
        return *this;
    }

    const float* raw_ptr() const { return data_; }
    size_t size() const { return n_; }
};

int main() {
    WeightTensor layer1(1024);
    const float* orig_addr = layer1.raw_ptr();

    WeightTensor layer2 = std::move(layer1); // O(1) pointer steal
    assert(layer2.raw_ptr() == orig_addr);
    assert(layer2.size() == 1024);
    assert(layer1.raw_ptr() == nullptr && layer1.size() == 0);

    WeightTensor layer3(16);
    layer3 = std::move(layer2);
    assert(layer3.raw_ptr() == orig_addr && layer2.raw_ptr() == nullptr);
    std::cout << "Ex 13 Passed! Zero-copy move verified.\n";
    return 0;
}
