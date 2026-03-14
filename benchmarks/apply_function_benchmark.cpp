#include "apply_function.h"

#include <benchmark/benchmark.h>

#include <cstdint>
#include <vector>

namespace {

void SmallCheapTransform(benchmark::State& state) {
  const int size = static_cast<int>(state.range(0));
  const int threads = static_cast<int>(state.range(1));

  std::vector<int> baseline(static_cast<size_t>(size), 1);
  std::vector<int> data = baseline;

  for (auto _ : state) {
    state.PauseTiming();
    data = baseline;
    state.ResumeTiming();

    ApplyFunction<int>(data, [](int& value) { ++value; }, threads);
    benchmark::DoNotOptimize(data);
  }

  state.SetItemsProcessed(state.iterations() * size);
}

void LargeHeavyTransform(benchmark::State& state) {
  const int size = static_cast<int>(state.range(0));
  const int threads = static_cast<int>(state.range(1));

  std::vector<std::uint64_t> baseline(static_cast<size_t>(size), 0x9e3779b97f4a7c15ull);
  std::vector<std::uint64_t> data = baseline;

  for (auto _ : state) {
    state.PauseTiming();
    data = baseline;
    state.ResumeTiming();

    ApplyFunction<std::uint64_t>(
        data,
        [](std::uint64_t& value) {
          std::uint64_t x = value;
          for (int i = 0; i < 1000; ++i) {
            x ^= (x << 7);
            x ^= (x >> 9);
            x *= 0x9e3779b97f4a7c15ull;
          }
          value = x;
        },
        threads);
    benchmark::DoNotOptimize(data);
  }

  state.SetItemsProcessed(state.iterations() * size);
}

}  // namespace

BENCHMARK(SmallCheapTransform)
    ->Args({64, 1})
    ->Args({64, 4})
    ->Unit(benchmark::kMicrosecond)
    ->UseRealTime();

BENCHMARK(LargeHeavyTransform)
    ->Args({1 << 20, 1})
    ->Args({1 << 20, 4})
    ->Unit(benchmark::kMillisecond)
    ->UseRealTime();

BENCHMARK_MAIN();
