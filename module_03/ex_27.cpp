/*
================================================================================
Exercise 27: Numerically Stable Online Softmax
================================================================================

1. AI SYSTEMS CONTEXT
Computing exp(x[i]) directly on attention logits overflows FP32 at x > 88.7 (producing NaN). Subtracting the row maximum before exponentiation is mandatory in all softmax and FlashAttention kernels.

2. C++ CRASH-COURSE CONCEPT
Standard safe softmax executes three passes: (1) find max_val, (2) compute out[i] = std::exp(x[i] - max_val) and accumulate sum, and (3) multiply each element by 1.0f / sum.

Example:
  float inv_sum = 1.0f / sum;
  for (size_t i = 0; i < n; ++i) out[i] *= inv_sum;

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void softmax_safe(const float* x, float* out, size_t n) that handles large positive/negative logits without overflow or underflow to NaN, ensuring outputs sum to 1.0f.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_03/ex_27.cpp -o ex_27 && ./ex_27

5. HARDWARE & MEMORY HINT
FlashAttention fuses passes 1 and 2 into a single pass using online max-rescaling, halving HBM memory reads across long context lengths.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <vector>

void softmax_safe(const float* x, float* out, size_t n) {
    // TODO: Your implementation here
}

int main() {
    // Large logits that would overflow naive exp(x)
    std::vector<float> logits = {1000.0f, 1001.0f, 1002.0f};
    std::vector<float> probs(3, 0.0f);
    softmax_safe(logits.data(), probs.data(), 3);

    float total = std::accumulate(probs.begin(), probs.end(), 0.0f);
    assert(std::fabs(total - 1.0f) < 1e-5f);
    assert(probs[2] > probs[1] && probs[1] > probs[0]);
    std::cout << "Ex 27 Passed!\n";
    return 0;
}
