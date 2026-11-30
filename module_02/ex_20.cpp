/*
================================================================================
Exercise 20: Module 2 Capstone - Zero-Allocation Feed-Forward Network (MLP)
================================================================================

1. AI SYSTEMS CONTEXT
During autoregressive token generation, executing an LLM MLP block must perform zero dynamic heap allocations inside the forward pass—reusing pre-allocated scratch tensors and passing views between projections.

2. C++ CRASH-COURSE CONCEPT
Combining std::unique_ptr weight ownership, std::span views, and pre-allocated workspace buffers achieves deterministic, allocation-free inference execution.

Example:
  // Forward pass takes const spans for inputs/weights and mutable span for scratch/output
  void mlp_step(std::span<const float> x, std::span<float> hidden_scratch,
                std::span<float> out);

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement class TinyMLP owning w1 ([hidden_dim, in_dim]) and w2 ([in_dim, hidden_dim]) via std::unique_ptr<float[]>. Implement void forward(std::span<const float> x, std::span<float> scratch, std::span<float> out) const computing out = W2 * ReLU(W1 * x) without calling new or std::vector inside forward.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_02/ex_20.cpp -o ex_20 && ./ex_20

5. HARDWARE & MEMORY HINT
Passing external scratch buffers decouples memory planning from operator math—the exact design pattern used by ggml_cgraph and TensorRT workspaces.
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <span>
#include <vector>

class TinyMLP {
    size_t in_dim_;
    size_t hidden_dim_;
    std::unique_ptr<float[]> w1_;
    std::unique_ptr<float[]> w2_;

public:
    TinyMLP(size_t in_dim, size_t hidden_dim, float w1_val, float w2_val)
        : in_dim_(in_dim), hidden_dim_(hidden_dim),
          w1_(std::make_unique<float[]>(hidden_dim * in_dim)),
          w2_(std::make_unique<float[]>(in_dim * hidden_dim)) {
        std::fill_n(w1_.get(), hidden_dim * in_dim, w1_val);
        std::fill_n(w2_.get(), in_dim * hidden_dim, w2_val);
    }

    void forward(std::span<const float> x, std::span<float> scratch,
                 std::span<float> out) const {
        // TODO: 1) scratch = ReLU(W1 * x)   2) out = W2 * scratch
    }
};

int main() {
    TinyMLP mlp(2, 4, 0.5f, 0.25f);
    std::vector<float> x = {2.0f, 4.0f};
    std::vector<float> scratch(4, 0.0f);
    std::vector<float> out(2, 0.0f);
    mlp.forward(x, scratch, out);

    // W1 * x = [3, 3, 3, 3] -> ReLU -> W2 * h = [3, 3]
    assert(std::fabs(out[0] - 3.0f) < 1e-5f && std::fabs(out[1] - 3.0f) < 1e-5f);
    std::cout << "Ex 20 Passed! Module 2 Complete.\n";
    return 0;
}
