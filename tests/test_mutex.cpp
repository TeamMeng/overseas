#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <ios>
#include <iostream>
#include <latch>
#include <mutex>
#include <overseas/mutex.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

constexpr int RUNS = 7;
uint64_t g_conter = 0;
std::uint64_t g_target = 0;

uint64_t OperationsForThread(std::size_t thread_index,
                             std::size_t thread_count) {
  const uint64_t base = g_target / thread_count;
  const uint64_t remainder = g_target % thread_count;
  return base + (thread_index < remainder ? 1 : 0);
}

template <typename Operation>
std::chrono::nanoseconds BenchmarkThreads(std::size_t thread_count,
                                          Operation &&operation) {
  std::latch ready(static_cast<std::ptrdiff_t>(thread_count));
  std::latch start_gate(1);
  std::latch finished(static_cast<std::ptrdiff_t>(thread_count));

  std::vector<std::thread> threads;
  threads.reserve(thread_count);
  for (std::size_t thread_index = 0; thread_index < thread_count;
       ++thread_index) {
    threads.emplace_back([&, thread_index]() {
      ready.count_down();
      start_gate.wait();
      operation(thread_index, OperationsForThread(thread_index, thread_count));
      finished.count_down();
    });
  }

  ready.wait();
  const auto begin = std::chrono::steady_clock::now();
  start_gate.count_down();
  finished.wait();
  const auto end = std::chrono::steady_clock::now();

  for (std::thread &thread : threads) {
    thread.join();
  }

  return std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
}

template <typename Mutex>
std::chrono::nanoseconds BenchmarkMutex(std::size_t thread_count) {
  Mutex mutex;
  g_conter = 0;
  const auto elapsed = BenchmarkThreads(
      thread_count, [&mutex](std::size_t, uint64_t operations) {
        for (uint64_t index = 0; index < operations; ++index) {
          std::lock_guard<Mutex> lock(mutex);
          ++g_conter;
        }
      });
  if (g_conter != g_target) {
    throw std::runtime_error("mutex correctness check failed");
  }
  return elapsed;
}

template <typename Benchmark> double Run(Benchmark &&benchmark) {
  long double total_nanoseconds = 0.0L;
  for (int run = 0; run < RUNS; ++run) {
    total_nanoseconds += static_cast<long double>(benchmark().count());
  }
  return static_cast<double>(total_nanoseconds / RUNS);
}

void PrintResult(std::string_view name, double total_nanoseconds) {
  const double nanoseconds_per_operation =
      total_nanoseconds / static_cast<double>(g_target);
  std::cout << std::left << std::setw(30) << name << std::right
            << total_nanoseconds << " ns\ttotal, " << nanoseconds_per_operation
            << "ns/op\n";
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Usage: ./test_mutex count\n";
    return EXIT_FAILURE;
  }
  g_target = std::stoull(argv[1]);

  std::cout << std::fixed << std::setprecision(2);
  std::cout << "operations: " << g_target << ", average of " << RUNS
            << " runs\n\n";

  const std::vector<std::size_t> thread_counts = {1, 2, 4, 8, 10};
  for (const std::size_t thread_count : thread_counts) {
    std::cout << "threads " << thread_count << "\n";
    PrintResult("atomic_flag::Spinlock", Run([&]() {
                  return BenchmarkMutex<overseas::Spinlock>(thread_count);
                }));
    PrintResult("std::mutex", Run([&]() {
                  return BenchmarkMutex<std::mutex>(thread_count);
                }));
    std::cout << "\n";
  }

  return EXIT_SUCCESS;
}
