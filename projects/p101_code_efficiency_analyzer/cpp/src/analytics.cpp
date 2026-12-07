#include "app.hpp"

#include <algorithm>

namespace eff {

long long floorMean(long long total, long long count) {
  if (count <= 0) {
    return 0;
  }
  return total / count;
}

long long lowerMedian(const std::vector<long long> &values) {
  if (values.empty()) {
    return 0;
  }
  std::size_t index = (values.size() - 1) / 2;
  return values[index];
}

void cmdStats(Store &store, const std::vector<std::string> &args) {
  if (!args.empty()) {
    printf("ERR SYNTAX\n");
    return;
  }
  int count = store.count();
  if (count == 0) {
    printf("STATS count=0 ops_total=0 ops_mean=0 ops_median=0 space_total=0 "
           "score_mean=0 score_median=0 score_min=0 score_max=0 "
           "grade_a=0 grade_b=0 grade_c=0 grade_d=0 grade_e=0\n");
    return;
  }
  long long opsTotal = 0;
  long long spaceTotal = 0;
  long long scoreTotal = 0;
  long long scoreMin = 10000;
  long long scoreMax = 0;
  long long gradeCounts[5] = {0, 0, 0, 0, 0};
  std::vector<long long> opsValues;
  std::vector<long long> scoreValues;
  opsValues.reserve(store.items.size());
  scoreValues.reserve(store.items.size());
  for (std::size_t i = 0; i < store.items.size(); ++i) {
    const Record &record = store.items[i];
    long long score = scoreOf(record);
    opsTotal += record.ops;
    spaceTotal += record.space;
    scoreTotal += score;
    scoreValues.push_back(score);
    opsValues.push_back(record.ops);
    if (score < scoreMin) {
      scoreMin = score;
    }
    if (score > scoreMax) {
      scoreMax = score;
    }
    std::string grade = gradeOf(record);
    int slot = static_cast<int>(grade[0] - 'A');
    gradeCounts[slot] += 1;
  }
  std::sort(opsValues.begin(), opsValues.end());
  std::sort(scoreValues.begin(), scoreValues.end());
  printf("STATS count=%d ops_total=%lld ops_mean=%lld ops_median=%lld space_total=%lld "
         "score_mean=%lld score_median=%lld score_min=%lld score_max=%lld "
         "grade_a=%lld grade_b=%lld grade_c=%lld grade_d=%lld grade_e=%lld\n",
         count, opsTotal, floorMean(opsTotal, count), lowerMedian(opsValues),
         spaceTotal, floorMean(scoreTotal, count), lowerMedian(scoreValues),
         scoreMin, scoreMax, gradeCounts[0], gradeCounts[1], gradeCounts[2],
         gradeCounts[3], gradeCounts[4]);
}

}  // namespace eff
