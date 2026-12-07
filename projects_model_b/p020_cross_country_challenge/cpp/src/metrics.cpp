#include "common.hpp"

namespace engine {

namespace {

i64 sorted_mean(const std::vector<i64>& values) {
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 sorted_median(std::vector<i64> values) {
  std::sort(values.begin(), values.end());
  std::size_t size = values.size();
  std::size_t middle = size / 2;
  if (size % 2 == 1) {
    return values[middle];
  }
  return (values[middle - 1] + values[middle]) / 2;
}

i64 nearest_rank(std::vector<i64> values, i64 percent) {
  std::sort(values.begin(), values.end());
  i64 size = static_cast<i64>(values.size());
  i64 rank = (percent * size + 99) / 100;
  if (rank < 1) {
    rank = 1;
  }
  if (rank > size) {
    rank = size;
  }
  return values[static_cast<std::size_t>(rank - 1)];
}

}  // namespace

bool summarize(const std::vector<RunRecord>& results, Stats& out) {
  if (results.empty()) {
    return false;
  }
  std::vector<i64> times;
  times.reserve(results.size());
  for (const RunRecord& record : results) {
    times.push_back(record.time);
  }
  i64 avg = sorted_mean(times);
  i64 p90 = nearest_rank(times, 90);
  i64 p10 = nearest_rank(times, 10);
  i64 flagged = 0;
  for (i64 value : times) {
    if (value * 100 > avg * 150) {
      flagged += 1;
    }
  }
  out.results = static_cast<i64>(times.size());
  out.mean = avg;
  out.median = sorted_median(times);
  out.p90 = p90;
  out.spread = p90 - p10;
  out.outliers = flagged;
  return true;
}

std::string render_stats(const Stats& stats, std::size_t rig_count) {
  std::ostringstream out;
  out << "STATS rigs=" << rig_count << " results=" << stats.results
      << " mean=" << stats.mean << " median=" << stats.median
      << " p90=" << stats.p90 << " spread=" << stats.spread
      << " outliers=" << stats.outliers;
  return out.str();
}

}  // namespace engine
