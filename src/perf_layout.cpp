//////////////////////////////////////////////////
// Memory footprint of AoS: 30.517578 MiB
// Memory footprint of SoA: 30.517578 MiB
// aos_avg_dir [1e+05, 0, 0]
// aos_avg_dir runtime 0.316828ms
// soa_avg_dir [1e+05, 0, 0]
// soa_avg_dir runtime 0.115133ms

#include <algorithm>  // std::transform
#include <array>      // std::array
#include <chrono>     // std::chrono::*
#include <functional> // std::function
#include <limits>     //std::numeric_limits
#include <print>      // std::println
#include <vector>     // std::vector

using namespace std::chrono_literals;
using watch = std::chrono::high_resolution_clock;
using duration = std::chrono::duration<double, std::milli>;

template <typename CTNR> auto footprint(const CTNR& ctrn) {
  auto n_bytes = ctrn.size() * sizeof(typename CTNR::value_type);
  return static_cast<double>(n_bytes) / (1024 * 1024);
}

int main() {

  constexpr unsigned int n_data = 100'000U;

  // Struct
  struct Ray {
    std::array<double, 3> org;
    std::array<double, 3> dir;
    double tmin;
    double tmax;
    std::array<std::byte, 256> payload;
  };

  auto init = Ray{.org = {1, 0, 0},
                  .dir = {1, 0, 0},
                  .tmin = 0,
                  .tmax = std::numeric_limits<double>::max(),
                  .payload = {}};

  // Array of Structs (AoS)
  auto aos = std::vector<Ray>(n_data, init);

  struct Rays {
    std::vector<std::array<double, 3>> org;
    std::vector<std::array<double, 3>> dir;
    std::vector<double> tmin;
    std::vector<double> tmax;
    std::vector<std::array<std::byte, 256>> payload;
    Rays(unsigned int n, const struct Ray& init)
        : org(n, init.org), dir(n, init.dir), tmin(n, init.tmin), tmax(n, init.tmax),
          payload(n, init.payload) {}
  };

  // Struct of Arrays (SoA)
  auto soa = Rays{n_data, init};

  std::println("Memory footprint of AoS: {:.6f} MiB", footprint(aos));
  std::println("Memory footprint of SoA: {:.6f} MiB",
               footprint(soa.org) + footprint(soa.dir) + footprint(soa.tmin) + footprint(soa.tmax) +
                   footprint(soa.payload));

  auto aos_avg_dir = [](const std::vector<Ray>& aos) -> std::array<double, 3> {
    std::array<double, 3> res = {};
    for (const auto& ray : aos) {
      std::ranges::transform(ray.dir, res, res.begin(), std::plus{});
    }
    return res;
  };
  auto soa_avg_dir = [](const Rays& soa) -> std::array<double, 3> {
    std::array<double, 3> res = {};
    for (const auto& dir : soa.dir) {
      std::ranges::transform(dir, res, res.begin(), std::plus{});
    }
    return res;
  };

  // perform op + measure time
  {
    aos_avg_dir(aos); // warmup
    aos_avg_dir(aos); // warmup
    auto start = watch::now();
    auto dir = aos_avg_dir(aos);
    auto end = watch::now();
    auto runtime = duration(end - start);
    std::println("aos_avg_dir {}", dir);
    std::println("aos_avg_dir runtime {}", runtime);
  }
  {
    soa_avg_dir(soa); // warmup
    soa_avg_dir(soa); // warmup
    auto start = watch::now();
    auto dir = soa_avg_dir(soa);
    auto end = watch::now();
    auto runtime = duration(end - start);
    std::println("soa_avg_dir {}", dir);
    std::println("soa_avg_dir runtime {}", runtime);
  }

  return 0;
}
