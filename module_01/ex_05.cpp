/*
================================================================================
Exercise 05: Pointer Arithmetic & Strided Embedding Lookup
================================================================================

1. AI SYSTEMS CONTEXT
In LLM inference, the token embedding layer maps integer token IDs to rows of a large [vocab_size, hidden_dim] matrix. Computing row addresses via pointer arithmetic avoids multi-dimensional array indirection overhead.

2. C++ CRASH-COURSE CONCEPT
Adding an integer offset k to a pointer T* base advances the memory address by k * sizeof(T) bytes. This enables jumping directly to the start of row r in a flat matrix buffer via const float* row_ptr = table + r * cols.

Example:
  const float matrix[6] = {1, 2, 3, 4, 5, 6}; // 2x3 row-major
  const float* row1 = matrix + 1 * 3;          // Points directly to element 4
  float val = *(row1 + 2);                     // Reads element 6

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement bool lookup_embedding(const float* embed_table, size_t vocab_size, size_t hidden_dim, size_t token_id, float* out_vec).
If token_id >= vocab_size or pointers are null, return false. Otherwise, copy hidden_dim floats starting at row token_id into out_vec using pointer arithmetic and return true.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_05.cpp -o ex_05 && ./ex_05

5. HARDWARE & MEMORY HINT
Sequential reads along row_ptr[0 .. hidden_dim - 1] stream contiguously through CPU L1 cache lines, maximizing spatial locality.
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>

bool lookup_embedding(const float* embed_table, size_t vocab_size,
                      size_t hidden_dim, size_t token_id, float* out_vec) {
    // TODO: Your implementation here
    if (embed_table == nullptr || out_vec == nullptr || token_id >= vocab_size) {
      return false; }
    const float* row_ptr = embed_table + token_id * hidden_dim;
    for (size_t i = 0; i < hidden_dim; i++) {
      *(out_vec + i) = *(row_ptr + i);
    }
    return true;
    
}

int main() {
    // Vocab = 3, Hidden = 4
    float table[12] = {
        0.1f, 0.2f, 0.3f, 0.4f,
        1.1f, 1.2f, 1.3f, 1.4f,
        2.1f, 2.2f, 2.3f, 2.4f
    };
    float out[4] = {0};
    assert(!lookup_embedding(table, 3, 4, 3, out)); // Out-of-vocab check
    assert(lookup_embedding(table, 3, 4, 2, out));
    assert(out[0] == 2.1f && out[3] == 2.4f);
    std::cout << "Ex 05 Passed!\n";
    return 0;
}
