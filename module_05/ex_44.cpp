/*
================================================================================
Exercise 44: std::atomic Counters & Memory Ordering for Token Telemetry
================================================================================

1. AI SYSTEMS CONTEXT
Inference servers expose live Prometheus metrics (total tokens generated, active sequences, KV-cache evictions) updated concurrently by worker threads without acquiring expensive OS mutexes.

2. C++ CRASH-COURSE CONCEPT
std::atomic<uint64_t> provides lock-free hardware atomic read-modify-write instructions (such as LOCK XADD on x86). For simple statistics counters where no other memory writes depend on the counter, std::memory_order_relaxed avoids memory fence overhead while still guaranteeing atomicity.

Example:
  #include <atomic>
  std::atomic<uint64_t> tokens_generated{0};
  tokens_generated.fetch_add(1, std::memory_order_relaxed);
  uint64_t total = tokens_generated.load(std::memory_order_relaxed);

3. PROBLEM STATEMENT & TECHNICAL SPEC
Implement struct InferenceMetrics containing std::atomic<uint64_t> prompt_tokens{0} and std::atomic<uint64_t> generated_tokens{0}, plus methods record_prompt(uint64_t n), record_generated(uint64_t n), and total_tokens() const using std::memory_order_relaxed.

4. COMPILE & RUN COMMAND
  g++ -std=c++20 -O2 -pthread -Wall -Wextra -fsanitize=address module_05/ex_44.cpp -o ex_44 && ./ex_44

5. HARDWARE & MEMORY HINT
Under -fsanitize=address or -fsanitize=thread (TSan), plain uint64_t++ from multiple threads is flagged as a data race, whereas std::atomic::fetch_add is completely race-free.
================================================================================
*/

#include <atomic>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

struct InferenceMetrics {
    std::atomic<uint64_t> prompt_tokens{0};
    std::atomic<uint64_t> generated_tokens{0};

    void record_prompt(uint64_t n) {
        // TODO: Atomically add n with memory_order_relaxed
    }

    void record_generated(uint64_t n) {
        // TODO: Atomically add n with memory_order_relaxed
    }

    uint64_t total_tokens() const {
        // TODO: Atomically load both counters and return their sum
        return 0;
    }
};

int main() {
    InferenceMetrics metrics;
    std::vector<std::thread> workers;
    for (int t = 0; t < 4; ++t) {
        workers.emplace_back([&]() {
            for (int i = 0; i < 1000; ++i) {
                metrics.record_prompt(2);
                metrics.record_generated(3);
            }
        });
    }
    for (auto& w : workers) w.join();

    assert(metrics.prompt_tokens.load() == 8000);
    assert(metrics.generated_tokens.load() == 12000);
    assert(metrics.total_tokens() == 20000);
    std::cout << "Ex 44 Passed!\n";
    return 0;
}
