/*
================================================================================
Exercise 39: Type-Safe Generic TypedTensor<T> Class Template
================================================================================

1. AI SYSTEMS CONTEXT
An LLM inference runtime stores token IDs in int32_t tensors, masks in uint8_t tensors, quantized weights in int8_t tensors, and activations in float tensors.

2. C++ CRASH-COURSE CONCEPT
A class template (template <typename T> class TypedTensor) parameterizes the buffer element type while reusing identical shape, stride, and RAII memory management logic across all data types.

Example:
  template <typename T>
  class TypedBuffer {
      std::unique_ptr<T[]> buf_;
  public:
      explicit TypedBuffer(size_t n) : buf_(std::make_unique<T[]>(n)) {}
      T* data() { return buf_.get(); }
  };

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement template <typename T> class TypedTensor supporting 2D shape (rows, cols), RAII storage via std::unique_ptr<T[]>, element accessor T& operator()(size_t r, size_t c), size_t byte_size() const (rows * cols * sizeof(T)), and std::span<T> span().

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_04/ex_39.cpp -o ex_39 && ./ex_39

5. HARDWARE & MEMORY HINT
Querying byte_size() with sizeof(T) ensures DMA copy calls (cudaMemcpy / std::memcpy) never under-copy multi-byte types.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <span>

template <typename T>
class TypedTensor {
    size_t rows_;
    size_t cols_;
    std::unique_ptr<T[]> data_;

public:
    TypedTensor(size_t rows, size_t cols)
        : rows_(rows), cols_(cols), data_(std::make_unique<T[]>(rows * cols)) {}

    T& operator()(size_t r, size_t c) {
        // TODO: Your implementation here
        return data_[0];
    }

    size_t byte_size() const {
        // TODO: Your implementation here
        return 0;
    }

    std::span<T> span() {
        // TODO: Your implementation here
        return {};
    }
};

int main() {
    TypedTensor<int32_t> tokens(2, 8);
    tokens(1, 7) = 128001;
    assert(tokens(1, 7) == 128001);
    assert(tokens.byte_size() == 64);

    TypedTensor<uint8_t> mask(2, 8);
    assert(mask.byte_size() == 16);
    assert(mask.span().size() == 16);
    std::cout << "Ex 39 Passed!\n";
    return 0;
}
