/*
================================================================================
Exercise 01: Exact-Width Types & KV-Cache VRAM Footprint Calculator
================================================================================

1. AI SYSTEMS CONTEXT
Inference engines like vLLM pre-allocate GPU/CPU memory blocks before serving requests. Relying on platform-dependent types like int or long causes silent integer overflows when calculating multi-gigabyte KV-cache footprints for 70B-parameter models.

2. C++ CRASH-COURSE CONCEPT
In C++, standard integer sizes vary across operating systems, whereas <cstdint> guarantees exact bit widths (uint8_t = 1 byte, int32_t = 4 bytes, uint64_t = 8 bytes). Always use size_t (unsigned 64-bit on 64-bit CPUs) for array lengths and byte counts, and sizeof(T) to query exact byte sizes at compile time.

Example:
  #include <cstdint>
  #include <cstddef>
  size_t fp16_bytes = sizeof(uint16_t); // Guaranteed 2 bytes
  uint64_t params = 70ULL * 1000 * 1000 * 1000; // Use ULL suffix to avoid 32-bit overflow

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement uint64_t compute_kv_cache_bytes(uint32_t num_layers, uint32_t num_kv_heads, uint32_t head_dim, uint32_t seq_len, uint32_t batch_size, uint8_t bytes_per_elem).
Each token in each layer stores both a Key vector and a Value vector of size num_kv_heads * head_dim.
Return total bytes across the batch, or 0 if any input is 0.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_01.cpp -o ex_01 && ./ex_01

5. HARDWARE & MEMORY HINT
Multiplying two uint32_t values in C++ produces a uint32_t temporary before assignment, wrapping around at 4 GiB. Cast the first operand to uint64_t before multiplying, and remember the factor of 2 for both K and V caches.
================================================================================
*/

#include <cassert>
#include <cstdint>
#include <iostream>

uint64_t compute_kv_cache_bytes(uint32_t num_layers, uint32_t num_kv_heads,
                                uint32_t head_dim, uint32_t seq_len,
                                uint32_t batch_size, uint8_t bytes_per_elem) {
    // TODO: Your implementation here
    return static_cast<uint64_t>
    (2)
    * num_layers
    * num_kv_heads
    * head_dim
    * seq_len
    * batch_size
    * bytes_per_elem;
}

int main() {
    // Llama-3-8B config: 32 layers, 8 KV heads, 128 head_dim, 4096 seq, batch 1, FP16 (2B)
    uint64_t bytes = compute_kv_cache_bytes(32, 8, 128, 4096, 1, 2);
    assert(bytes == 536870912ULL); // 512 MiB
    assert(compute_kv_cache_bytes(32, 8, 128, 0, 1, 2) == 0ULL);
    std::cout << "Ex 01 Passed! KV Cache: " << bytes / (1024 * 1024) << " MiB\n";
    return 0;
}
