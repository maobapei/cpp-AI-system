/*
================================================================================
Exercise 50: Module 5 Capstone - Multi-Threaded Quantized Transformer FFN Block via C-ABI
================================================================================

1. AI SYSTEMS CONTEXT
Real-world edge LLM inference combines everything in this curriculum: quantized INT8 weights, RMSNorm, SwiGLU activation, pre-allocated arena scratch buffers, multi-core threading, and a clean C-ABI boundary.

2. C++ CRASH-COURSE CONCEPT
An end-to-end Llama-style SwiGLU FFN layer executes:
  1. x_norm = RMSNorm(x, rms_weight)
  2. gate   = dequant(W_gate * x_norm)
  3. up     = dequant(W_up   * x_norm)
  4. hidden = SiLU(gate) * up
  5. out    = x + dequant(W_down * hidden)  (Residual connection)

Example:
  // Pre-allocate scratch buffers once at model init; reuse across every token!

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement extern "C" void quantized_swiglu_ffn_step(...) combining:
1) RMSNorm on input x [hidden_dim],
2) Parallel INT8 weight-only GEMV for W_gate [inter_dim, hidden_dim] and W_up [inter_dim, hidden_dim],
3) Fused SwiGLU activation hidden[i] = SiLU(gate[i]) * up[i],
4) Parallel INT8 weight-only GEMV for W_down [hidden_dim, inter_dim] + residual add into out[hidden_dim].

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -pthread -Wall -Wextra -fsanitize=address module_05/ex_50.cpp -o ex_50 && ./ex_50

5. HARDWARE & MEMORY HINT
Notice how weight-only quantization (INT8 weights * FP32 activations) avoids quantizing activations at runtime while still cutting weight memory bandwidth by 4x!
================================================================================
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

extern "C" {

void quantized_swiglu_ffn_step(
    const float* x,               // [hidden_dim]
    const float* rms_weight,      // [hidden_dim]
    const int8_t* w_gate, float s_gate, // [inter_dim, hidden_dim]
    const int8_t* w_up,   float s_up,   // [inter_dim, hidden_dim]
    const int8_t* w_down, float s_down, // [hidden_dim, inter_dim]
    float* scratch_norm,          // [hidden_dim]
    float* scratch_gate,          // [inter_dim]
    float* scratch_up,            // [inter_dim]
    float* out,                   // [hidden_dim]
    size_t hidden_dim,
    size_t inter_dim,
    size_t num_threads
) {
    // TODO:
    // 1. RMSNorm: scratch_norm = rmsnorm(x, rms_weight, eps=1e-5f)
    // 2. Parallel W_gate & W_up GEMV (INT8 weights * FP32 scratch_norm * scale)
    // 3. SwiGLU: scratch_gate[i] = silu(scratch_gate[i]) * scratch_up[i]
    // 4. Parallel W_down GEMV + residual: out[r] = x[r] + dot(w_down[r], scratch_gate) * s_down
}

} // extern "C"

int main() {
    size_t H = 8, I = 16;
    std::vector<float> x(H, 1.0f);
    std::vector<float> rms_w(H, 1.0f);
    std::vector<int8_t> w_gate(I * H, 10);
    std::vector<int8_t> w_up(I * H, 5);
    std::vector<int8_t> w_down(H * I, 2);

    std::vector<float> s_norm(H, 0.0f);
    std::vector<float> s_gate(I, 0.0f);
    std::vector<float> s_up(I, 0.0f);
    std::vector<float> out(H, 0.0f);

    quantized_swiglu_ffn_step(
        x.data(), rms_w.data(),
        w_gate.data(), 0.1f,
        w_up.data(),   0.1f,
        w_down.data(), 0.1f,
        s_norm.data(), s_gate.data(), s_up.data(), out.data(),
        H, I, 2
    );

    // Verify numerical calculation:
    // rms_norm(all 1s) -> ~1.0 (1 / sqrt(1 + 1e-5))
    float inv_rms = 1.0f / std::sqrt(1.0f + 1e-5f);
    float gate_val = (8.0f * 10.0f * inv_rms) * 0.1f; // ~8.0
    float up_val   = (8.0f * 5.0f  * inv_rms) * 0.1f; // ~4.0
    float silu_g   = gate_val / (1.0f + std::exp(-gate_val));
    float hid_val  = silu_g * up_val;
    float expected = 1.0f + (16.0f * 2.0f * hid_val) * 0.1f;

    for (float v : out) {
        assert(std::fabs(v - expected) < 1e-3f);
    }
    std::cout << "Ex 50 Passed! All 50 AI Systems C++ Exercises Complete!\n";
    return 0;
}
