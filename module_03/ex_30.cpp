/*
================================================================================
Exercise 30: Module 3 Capstone - Arena-Backed RoPE (Rotary Position Embedding)
================================================================================

1. AI SYSTEMS CONTEXT
Modern LLMs (Llama, Qwen, DeepSeek) encode token positions by rotating pairs of features (x[2*i], x[2*i+1]) in Query and Key heads using precomputed cosine/sine frequency tables.

2. C++ CRASH-COURSE CONCEPT
RoPE rotates each 2D pair at dimension index i (for 0 <= i < head_dim / 2) at sequence position pos by angle theta_i = pos * pow(theta_base, -2.0f * i / head_dim):
  x'[2*i]     = x[2*i] * cos(theta) - x[2*i + 1] * sin(theta)
  x'[2*i + 1] = x[2*i] * sin(theta) + x[2*i + 1] * cos(theta)

Example:
  float x0 = vec[2 * i], x1 = vec[2 * i + 1];
  vec[2 * i]     = x0 * cos_val - x1 * sin_val;
  vec[2 * i + 1] = x0 * sin_val + x1 * cos_val;

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void apply_rope_inplace(float* vec, size_t head_dim, size_t pos, float theta_base = 10000.0f) assuming head_dim is even.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_03/ex_30.cpp -o ex_30 && ./ex_30

5. HARDWARE & MEMORY HINT
Read both x0 and x1 into local registers before writing either back so you do not overwrite vec[2 * i] before computing vec[2 * i + 1].
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

void apply_rope_inplace(float* vec, size_t head_dim, size_t pos,
                        float theta_base = 10000.0f) {
    // TODO: Your implementation here
}

int main() {
    std::vector<float> q = {1.0f, 0.0f, 1.0f, 0.0f};
    apply_rope_inplace(q.data(), 4, 0); // pos = 0 -> angle = 0 -> identity rotation
    assert(std::fabs(q[0] - 1.0f) < 1e-5f && std::fabs(q[1]) < 1e-5f);

    apply_rope_inplace(q.data(), 4, 1); // pos = 1, i = 0 -> angle = 1.0 rad
    assert(std::fabs(q[0] - std::cos(1.0f)) < 1e-5f);
    assert(std::fabs(q[1] - std::sin(1.0f)) < 1e-5f);
    std::cout << "Ex 30 Passed! Module 3 Complete.\n";
    return 0;
}
