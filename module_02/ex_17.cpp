/*
================================================================================
Exercise 17: Zero-Copy Tokenizer Vocabulary Lookup with std::string_view
================================================================================

1. AI SYSTEMS CONTEXT
Loading a 128,256-token GGUF vocabulary (like Llama-3) into individual std::string objects triggers 128K separate heap allocations. Storing all token strings in one contiguous byte blob and indexing them via std::string_view cuts load latency by orders of magnitude.

2. C++ CRASH-COURSE CONCEPT
std::string_view (C++17) is a non-owning (const char*, size_t) view into an existing character buffer. Creating substrings with sv.substr(pos, len) runs in O(1) without allocating heap memory.

Example:
  #include <string_view>
  const char* blob = "hello world";
  std::string_view tok(blob + 6, 5); // "world" - zero heap allocation

3. PROBLEM STATEMENT & TECHNICAL SPEC
Given a packed character buffer vocab_blob and an array of byte offsets offsets of size vocab_size + 1 (where token i spans [offsets[i], offsets[i+1])), implement std::string_view decode_token(const char* vocab_blob, const std::vector<size_t>& offsets, size_t token_id).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_17.cpp -o ex_17 && ./ex_17

5. HARDWARE & MEMORY HINT
Because std::string_view is not null-terminated at its slice boundary, always construct it with explicit length offsets[id + 1] - offsets[id].
================================================================================
*/

#include <cassert>
#include <cstddef>
#include <iostream>
#include <string_view>
#include <vector>

std::string_view decode_token(const char* vocab_blob,
                              const std::vector<size_t>& offsets,
                              size_t token_id) {
    // TODO: Return empty string_view if token_id is out of range
    return {};
}

int main() {
    const char* blob = "<bos>The quickfox";
    std::vector<size_t> offsets = {0, 5, 8, 14, 17}; // 4 tokens
    assert(decode_token(blob, offsets, 0) == "<bos>");
    assert(decode_token(blob, offsets, 2) == " quick");
    assert(decode_token(blob, offsets, 3) == "fox");
    assert(decode_token(blob, offsets, 4).empty());
    std::cout << "Ex 17 Passed!\n";
    return 0;
}
