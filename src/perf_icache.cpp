//////////////////////////////////////////////////
// Memory footprint of data: 0.038147 MiB
// inline function:              0.040011ms
// single dispatch:              0.050491ms
// 1/3 dispatch via switch:      0.056661ms
// 1/4 dispatch via switch:      0.148734ms
// 1/5 dispatch via switch:      0.177253ms
// 1/40 random select:           0.179644ms

#include <chrono>     // std::chrono::*
#include <functional> // std::function
#include <print>      // std::println
#include <random>     // std::mt19937, std::uniform_*
#include <utility>    // std::integer_sequence
#include <vector>     // std::vector

using namespace std::chrono_literals;
using watch = std::chrono::high_resolution_clock;
using duration = std::chrono::duration<double, std::milli>;

template <int N> inline int func(int arg) { return arg + N; }
// template <int N> inline int func(int arg) { return std::sqrt(arg + N) * std::sin(arg+N); }

template <unsigned int... Is> auto generate(std::integer_sequence<unsigned int, Is...> /*unused*/) {
  auto res = std::vector<std::function<int(int)>>{};
  ((res.push_back(func<Is>)), ...); // fold expression
  return res;
}

template <typename CTNR> auto footprint(const CTNR& ctrn) {
  auto n_bytes = ctrn.size() * sizeof(typename CTNR::value_type);
  return static_cast<double>(n_bytes) / (1024 * 1024);
}

int main() {

  constexpr auto n_ops = 40U;

  unsigned int idx = 0;

  auto ops = generate(std::make_integer_sequence<unsigned int, n_ops>{});

  std::minstd_rand0 gen(1);
  std::uniform_int_distribution<unsigned int> dist(0, n_ops - 1);

  constexpr auto n_data = 10'000U;
  auto data = std::vector<int>(n_data, 1);
  std::println("Memory footprint of data: {:.6f} MiB", footprint(data));

  auto test_inline = [&]() {
    auto start = watch::now();
    for (auto& value : data) {
      auto random = dist(gen);
      value = func<1>(value + random); // inline call
    }
    auto end = watch::now();
    auto runtime = duration(end - start);
    return runtime;
  };

  auto test_single_dispatch = [&]() {
    auto start = watch::now();
    for (auto& value : data) {
      auto random = dist(gen);
      value = ops[idx](value + random); // always same branch
    }
    auto end = watch::now();
    auto runtime = duration(end - start);
    return runtime;
  };

  auto test_3_dispatch = [&]() {
    auto start = watch::now();
    for (auto& value : data) {
      auto random = dist(gen);
      auto select = ++idx % 3;
      switch (select) {
      case 0:
        value = ops[0](value + random); // different branches, but not random
        break;
      case 1:
        value = ops[1](value + random); // different branches, but not random
        break;
      case 2:
        value = ops[2](value + random); // different branches, but not random
        break;
      }
    }
    auto end = watch::now();
    auto runtime = duration(end - start);
    return runtime;
  };

  auto test_4_dispatch = [&]() {
    auto start = watch::now();
    for (auto& value : data) {
      auto random = dist(gen);
      auto select = ++idx % 4;
      switch (select) {
      case 0:
        value = ops[0](value + random); // different branches, but not random
        break;
      case 1:
        value = ops[1](value + random); // different branches, but not random
        break;
      case 2:
        value = ops[2](value + random); // different branches, but not random
        break;
      case 3:
        value = ops[3](value + random); // different branches, but not random
        break;
      }
    }
    auto end = watch::now();
    auto runtime = duration(end - start);
    return runtime;
  };

  auto test_5_dispatch = [&]() {
    auto start = watch::now();
    for (auto& value : data) {
      auto random = dist(gen);
      auto select = ++idx % 4;
      switch (select) {
      case 0:
        value = ops[0](value + random); // different branches, but not random
        break;
      case 1:
        value = ops[1](value + random); // different branches, but not random
        break;
      case 2:
        value = ops[2](value + random); // different branches, but not random
        break;
      case 3:
        value = ops[3](value + random); // different branches, but not random
        break;
      case 4:
        value = ops[4](value + random); // different branches, but not random
        break;
      }
    }
    auto end = watch::now();
    auto runtime = duration(end - start);
    return runtime;
  };

  auto test_random_dispatch = [&]() {
    auto start = watch::now();
    for (auto& value : data) {
      auto random = dist(gen);
      value = ops[random](value + random); // force branch misprediction
    }
    auto end = watch::now();
    auto runtime = duration(end - start);
    return runtime;
  };

  test_inline(); // warmup
  test_inline(); // warmup
  std::println("inline function:         {:>15}", test_inline());
  test_single_dispatch(); // warmup
  test_single_dispatch(); // warmup
  std::println("single dispatch:         {:>15}", test_single_dispatch());
  test_3_dispatch(); // warmup
  test_3_dispatch(); // warmup
  std::println("1/3 dispatch via switch: {:>15}", test_3_dispatch());
  test_4_dispatch(); // warmup
  test_4_dispatch(); // warmup
  std::println("1/4 dispatch via switch: {:>15}", test_4_dispatch());
  test_5_dispatch(); // warmup
  test_5_dispatch(); // warmup
  std::println("1/5 dispatch via switch: {:>15}", test_5_dispatch());
  test_random_dispatch(); // warmup
  test_random_dispatch(); // warmup
  std::println("1/{} random select:      {:>15}", n_ops, test_random_dispatch());

  return EXIT_SUCCESS;
}
