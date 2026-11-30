/*
================================================================================
Exercise 19: Ring-Buffered Rolling KV-Cache with Move & View Semantics
================================================================================

1. AI SYSTEMS CONTEXT
Sliding-window attention (used in Mistral and Gemma-2) bounds memory usage during infinite-length generation by evicting the oldest KV entries in a circular buffer without shifting memory.

2. C++ CRASH-COURSE CONCEPT
Combining RAII ownership (std::unique_ptr<float[]>) with non-owning views (std::span<const float>) lets a cache class own a fixed ring buffer while exposing zero-copy slot pointers to attention kernels.

Example:
  size_t physical_slot = logical_step % window_size_;
  float* slot_ptr = buffer_.get() + physical_slot * head_dim_;

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement class SlidingKVCache with capacity window_size tokens of dimension head_dim. Implement void append(std::span<const float> vec) (writing into slot total_tokens_ % window_size_ and incrementing total_tokens_), std::span<const float> get_slot(size_t physical_idx) const, and size_t active_tokens() const (capped at window_size_).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_19.cpp -o ex_19 && ./ex_19

5. HARDWARE & MEMORY HINT
In-place ring overwrites keep the exact same physical cache lines warm across decoding steps, eliminating page faults and allocator jitter.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <span>
#include <vector>

class SlidingKVCache {
    size_t window_size_;
    size_t head_dim_;
    size_t total_tokens_ = 0;
    std::unique_ptr<float[]> buf_;

public:
    SlidingKVCache(size_t window_size, size_t head_dim)
        : window_size_(window_size), head_dim_(head_dim),
          buf_(std::make_unique<float[]>(window_size * head_dim)) {}

    void append(std::span<const float> vec) {
        // TODO: Your implementation here
    }

    std::span<const float> get_slot(size_t physical_idx) const {
        // TODO: Your implementation here
        return {};
    }

    size_t active_tokens() const {
        // TODO: Your implementation here
        return 0;
    }
};

int main() {
    SlidingKVCache cache(3, 2); // Window = 3 tokens, dim = 2
    cache.append(std::vector<float>{1.0f, 1.1f});
    cache.append(std::vector<float>{2.0f, 2.1f});
    cache.append(std::vector<float>{3.0f, 3.1f});
    assert(cache.active_tokens() == 3);

    cache.append(std::vector<float>{4.0f, 4.1f}); // Overwrites slot 0
    assert(cache.active_tokens() == 3);
    assert(cache.get_slot(0)[0] == 4.0f);
    assert(cache.get_slot(1)[0] == 2.0f);
    std::cout << "Ex 19 Passed!\n";
    return 0;
}
