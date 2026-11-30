/*
================================================================================
Exercise 15: Shared Storage & Weight Tying with std::shared_ptr
================================================================================

1. AI SYSTEMS CONTEXT
Models like Gemma, Qwen, and GPT-2 share the exact same weight tensor between the input token embedding layer and the final LM-head output projection ('weight tying'), saving hundreds of megabytes of RAM.

2. C++ CRASH-COURSE CONCEPT
std::shared_ptr<T> maintains an atomic reference count alongside the managed resource. Copying a shared_ptr increments the count without copying the underlying buffer; the buffer is freed only when the last owner is destroyed.

Example:
  #include <memory>
  auto storage = std::make_shared<std::vector<float>>(1024, 0.1f);
  auto alias = storage; // Reference count becomes 2; zero data copied!

3. PROBLEM STATEMENT & TECHNICAL SPEC
Define using TensorStorage = std::shared_ptr<std::vector<float>>; and struct SharedTensor holding TensorStorage storage, size_t rows, size_t cols. Implement SharedTensor create_shared_tensor(size_t rows, size_t cols, float val) and SharedTensor alias_tensor(const SharedTensor& src) sharing the same storage.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_15.cpp -o ex_15 && ./ex_15

5. HARDWARE & MEMORY HINT
Because std::shared_ptr uses atomic reference-count increments on copy/destruction, avoid copying shared_ptr inside tight inner compute loops—extract float* raw = t.storage->data(); once outside the loop.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

using TensorStorage = std::shared_ptr<std::vector<float>>;

struct SharedTensor {
    TensorStorage storage;
    size_t rows = 0;
    size_t cols = 0;
};

SharedTensor create_shared_tensor(size_t rows, size_t cols, float val) {
    // TODO: Your implementation here
    return {};
}

SharedTensor alias_tensor(const SharedTensor& src) {
    // TODO: Your implementation here
    return {};
}

int main() {
    auto embed_weights = create_shared_tensor(1000, 64, 0.25f);
    assert(embed_weights.storage.use_count() == 1);

    auto lm_head_weights = alias_tensor(embed_weights);
    assert(embed_weights.storage.use_count() == 2);

    (*lm_head_weights.storage)[0] = 7.5f;
    assert((*embed_weights.storage)[0] == 7.5f); // Both point to identical memory
    std::cout << "Ex 15 Passed!\n";
    return 0;
}
