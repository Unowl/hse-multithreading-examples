#pragma once

#include <functional>
#include <thread>
#include <vector>

template <typename T>
void ApplyFunction(std::vector<T>& data, const std::function<void(T&)>& transform,
                   const int threadCount = 1) {
  if (data.empty()) {
    return;
  }

  int workers = threadCount;
  if (workers <= 0) {
    workers = 1;
  }
  if (workers > static_cast<int>(data.size())) {
    workers = static_cast<int>(data.size());
  }

  if (workers == 1) {
    for (auto& item : data) {
      transform(item);
    }
    return;
  }

  const size_t baseChunk = data.size() / static_cast<size_t>(workers);
  const size_t remainder = data.size() % static_cast<size_t>(workers);

  std::vector<std::thread> threads;
  threads.reserve(static_cast<size_t>(workers));

  size_t start = 0;
  for (int i = 0; i < workers; ++i) {
    const size_t chunk = baseChunk + (static_cast<size_t>(i) < remainder ? 1u : 0u);
    const size_t end = start + chunk;

    threads.emplace_back([start, end, &data, &transform]() {
      for (size_t idx = start; idx < end; ++idx) {
        transform(data[idx]);
      }
    });

    start = end;
  }

  for (auto& thread : threads) {
    thread.join();
  }
}
