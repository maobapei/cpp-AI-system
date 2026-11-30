# 50 Progressive C++ Exercises for AI Systems & Edge LLM Inference

A from-scratch, hands-on C++17/C++20 curriculum designed for AI engineers transitioning into low-level ML infrastructure (`llama.cpp`, `vLLM`, `PyTorch ATen`, `CUDA`, and Edge LLM runtimes).

## Curriculum Overview

| Module | Exercises | Core C++ Concepts | AI Infrastructure Applications |
| :--- | :--- | :--- | :--- |
| **Module 1** | `module_01/ex_01.cpp` – `ex_10.cpp` | Fixed-width types (`<cstdint>`), references, raw pointers, stack vs. heap (`new[]`/`delete[]`), pointer arithmetic, AddressSanitizer | KV-cache VRAM sizing, `FloatBuffer` weight storage, 2D/4D tensor striding, out-of-bounds detection, naive GEMM |
| **Module 2** | `module_02/ex_11.cpp` – `ex_20.cpp` | `struct`/`class`, RAII, Rule of Five, move semantics (`&&`, `std::move`), `std::unique_ptr`, `std::shared_ptr`, `std::span`, `std::string_view` | RAII tensor buffers, weight tying, zero-copy tokenizer vocab lookup, strided matrix views, rolling KV-cache, zero-alloc MLP |
| **Module 3** | `module_03/ex_21.cpp` – `ex_30.cpp` | 64-byte cache lines, `alignas(64)`, `std::aligned_alloc`, bump/arena allocators, `__restrict__`, loop unrolling, AVX2 intrinsics | Cache-friendly `i-k-j` GEMM, zero-malloc forward pass arena, unrolled dot product, RMSNorm, safe Softmax, tiled transpose, RoPE |
| **Module 4** | `module_04/ex_31.cpp` – `ex_40.cpp` | Bitwise masks/shifts, `std::bit_cast`, bit-packing, `constexpr` LUTs, function & class templates | IEEE-754 inspection, FP32 <-> BF16/FP16 conversion, INT8 symmetric/asymmetric quantization, INT4 GGUF `Q4_0` packing & W8A8 GEMV |
| **Module 5** | `module_05/ex_41.cpp` – `ex_50.cpp` | `std::thread`, `std::mutex`, `std::condition_variable`, `std::atomic` memory ordering, false sharing padding, `extern "C"` ABI | Multi-core GEMV, thread-safe request queue, lock-free SPSC token ring buffer, reusable thread pool, zero-copy Python `ctypes` interop, quantized SwiGLU FFN |

## How to Compile & Run Any Exercise

Every `.cpp` file is 100% standalone, contains full documentation in its header comment, and includes `assert`-based unit tests in `main()`.

```bash
# Example: Compile and run Exercise 01 with AddressSanitizer enabled
g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address module_01/ex_01.cpp -o ex_01 && ./ex_01

# Example: Compile Module 3/4/5 SIMD & multi-threaded kernels
g++ -std=c++20 -O3 -march=native -pthread -Wall -Wextra -fsanitize=address module_05/ex_50.cpp -o ex_50 && ./ex_50
```

## Calling C-ABI Exercises (`ex_48` – `ex_50`) from Python

```bash
# Compile as a position-independent shared library (.so)
g++ -std=c++20 -O3 -fPIC -shared -DNO_MAIN module_05/ex_49.cpp -o libgemv.so
```

```python
import ctypes
import numpy as np

lib = ctypes.CDLL("./libgemv.so")
lib.c_abi_gemv.argtypes = [
    ctypes.POINTER(ctypes.c_float),
    ctypes.POINTER(ctypes.c_float),
    ctypes.POINTER(ctypes.c_float),
    ctypes.c_size_t,
    ctypes.c_size_t,
]

W = np.ones((4, 8), dtype=np.float32)
x = np.full((8,), 2.0, dtype=np.float32)
y = np.zeros((4,), dtype=np.float32)

lib.c_abi_gemv(
    W.ctypes.data_as(ctypes.POINTER(ctypes.c_float)),
    x.ctypes.data_as(ctypes.POINTER(ctypes.c_float)),
    y.ctypes.data_as(ctypes.POINTER(ctypes.c_float)),
    4,
    8,
)
print(y)  # [16. 16. 16. 16.]
```
