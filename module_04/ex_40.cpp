/*
================================================================================
Exercise 40: Module 4 Capstone - INT8 Quantized Matrix-Vector Kernel (W8A8 GEMV)
================================================================================

1. AI SYSTEMS CONTEXT
When both weights (int8_t) and activations (int8_t) are quantized, the inner loop performs integer multiply-accumulate into a wide int32_t register (preventing 8-bit overflow) and rescales by w_scale * x_scale once per output row.

2. C++ CRASH-COURSE CONCEPT
Multiplying two 8-bit signed integers yields up to 15 bits (-128 * -128 = 16384). Accumulating 4096 products requires a 32-bit signed accumulator (int32_t acc = 0) before converting to float at the end of the row.

Example:
  int32_t acc = 0;
  for (size_t k = 0; k < K; ++k) acc += int32_t(W_row[k]) * int32_t(x[k]);
  out[r] = static_cast<float>(acc) * (w_scale * x_scale);

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement void gemv_w8a8(const int8_t* W, float w_scale, const int8_t* x, float x_scale, float* out, size_t rows, size_t cols) computing out = (w_scale * x_scale) * (W * x).

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O3 -march=native -Wall -Wextra -fsanitize=address module_04/ex_40.cpp -o ex_40 && ./ex_40

5. HARDWARE & MEMORY HINT
Performing only one floating-point multiplication per matrix row instead of cols multiplications makes W8A8 GEMV dramatically faster on edge CPUs.
================================================================================
*/

#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

void gemv_w8a8(const int8_t* W, float w_scale, const int8_t* x, float x_scale,
               float* out, size_t rows, size_t cols) {
    // TODO: Your implementation here
}

int main() {
    // 2x4 INT8 weights, 4-element INT8 activation
    std::vector<int8_t> W = { 10,  20, 30, 40,
                             -5,   15, 25, 35};
    std::vector<int8_t> x = {2, 3, 4, 5};
    std::vector<float> out(2, 0.0f);

    // Row 0 dot = 20 + 60 + 120 + 200 = 400; * (0.1 * 0.5) = 20.0
    // Row 1 dot = -10 + 45 + 100 + 175 = 310; * 0.05 = 15.5
    gemv_w8a8(W.data(), 0.1f, x.data(), 0.5f, out.data(), 2, 4);
    assert(std::fabs(out[0] - 20.0f) < 1e-5f);
    assert(std::fabs(out[1] - 15.5f) < 1e-5f);
    std::cout << "Ex 40 Passed! Module 4 Complete.\n";
    return 0;
}
