/*
================================================================================
Exercise 23: Zero-Malloc Forward Pass via Bump / Arena Allocator
================================================================================

1. AI SYSTEMS CONTEXT
Calling malloc / new per intermediate activation tensor causes OS allocator lock contention and heap fragmentation. Engines like llama.cpp (ggml_gallocr) allocate one large contiguous arena upfront and bump an offset pointer for each tensor.

2. C++ CRASH-COURSE CONCEPT
A Bump Allocator (Arena) owns a single pre-allocated byte slab and maintains a cursor offset. Allocating bytes aligned to 64 bytes simply rounds cursor_ up, returns base_ + aligned_cursor, and advances cursor_. Resetting the entire arena between forward passes takes one instruction: cursor_ = 0.

Example:
  size_t aligned = (cursor + 63) & ~size_t(63);
  void* ptr = base + aligned;
  cursor = aligned + bytes;

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement class MemoryArena with constructor MemoryArena(size_t capacity_bytes), float* alloc_floats(size_t count) (64-byte aligned, returning nullptr if capacity is exceeded), void reset(), and size_t bytes_used() const.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_03/ex_23.cpp -o ex_23 && ./ex_23

5. HARDWARE & MEMORY HINT
Because std::make_unique<uint8_t[]> only guarantees max_align_t (16B) alignment on the base address, align the actual physical address uintptr_t addr = reinterpret_cast<uintptr_t>(slab_.get() + cursor_) to 64 bytes!
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>

class MemoryArena {
    size_t capacity_;
    size_t cursor_ = 0;
    std::unique_ptr<uint8_t[]> slab_;

public:
    explicit MemoryArena(size_t capacity_bytes)
        : capacity_(capacity_bytes), slab_(std::make_unique<uint8_t[]>(capacity_bytes)) {}

    float* alloc_floats(size_t count) {
        // TODO: Align pointer to 64 bytes, check capacity, advance cursor_
        return nullptr;
    }

    void reset() { cursor_ = 0; }
    size_t bytes_used() const { return cursor_; }
};

int main() {
    MemoryArena arena(4096);
    float* q = arena.alloc_floats(32); // 128 bytes
    float* k = arena.alloc_floats(32); // 128 bytes
    assert(q != nullptr && k != nullptr);
    assert(reinterpret_cast<uintptr_t>(k) - reinterpret_cast<uintptr_t>(q) >= 128);
    assert(arena.alloc_floats(2000) == nullptr); // Exceeds 4096B

    arena.reset();
    assert(arena.bytes_used() == 0);
    std::cout << "Ex 23 Passed!\n";
    return 0;
}
