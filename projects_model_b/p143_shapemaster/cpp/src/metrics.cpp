#include "common.hpp"

namespace engine {
namespace met {
namespace {
struct Stats {
  i64 count = 0;
  i64 total = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 minimum = 0;
  i64 maximum = 0;
  i64 p90 = 0;
  i64 layer_max = 0;
};

Stats calculate(const std::vector<Shape>& shapes) {
  Stats stats;
  std::vector<i64> areas;
  for (const Shape& shape : shapes) areas.push_back(shape.area());
  stats.count = static_cast<i64>(areas.size());
  if (areas.empty()) return stats;
  std::sort(areas.begin(), areas.end());
  for (i64 value : areas) stats.total += value;
  const size_t half = areas.size() / 2;
  stats.median = areas.size() % 2 == 1
      ? areas[half]
      : (areas[half - 1] + areas[half]) / 2;
  stats.mean = stats.total / stats.count;
  stats.minimum = areas.front();
  stats.maximum = areas.back();
  const size_t p90_index = static_cast<size_t>((9 * stats.count + 9) / 10 - 1);
  stats.p90 = areas[p90_index];
  for (const Shape& shape : shapes) {
    if (shape.layer > stats.layer_max) stats.layer_max = shape.layer;
  }
  return stats;
}
}  // namespace

std::string render_report(const std::vector<Shape>& shapes) {
  const Stats stats = calculate(shapes);
  return "OK REPORT count=" + std::to_string(stats.count) +
         " area_total=" + std::to_string(stats.total) +
         " area_mean=" + std::to_string(stats.mean) +
         " area_median=" + std::to_string(stats.median) +
         " area_min=" + std::to_string(stats.minimum) +
         " area_max=" + std::to_string(stats.maximum) +
         " area_p90=" + std::to_string(stats.p90) +
         " layer_max=" + std::to_string(stats.layer_max);
}
}  // namespace met
}  // namespace engine
