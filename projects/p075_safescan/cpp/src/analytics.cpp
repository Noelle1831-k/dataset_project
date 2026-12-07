#include "app.hpp"

namespace ss {

static int medianOf(std::vector<int> scores) {
  size_t size = scores.size();
  if (size == 0) {
    return 0;
  }
  std::sort(scores.begin(), scores.end());
  size_t middle = size / 2;
  if (size % 2 == 1) {
    return scores[middle];
  }
  return (scores[middle - 1] + scores[middle]) / 2;
}

std::string cmdStats(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 0)) {
    return "ERR SYNTAX";
  }
  std::vector<Item*> rows = sortedItems(store);
  int scanned = 0;
  int tampered = 0;
  long long total = 0;
  int peak = 0;
  std::vector<int> scores;
  for (Item* item : rows) {
    if (item->status == "SCANNED") {
      scanned += 1;
    }
    if (item->tampered != 0) {
      tampered += 1;
    }
    total += item->score;
    scores.push_back(item->score);
    if (item->score > peak) {
      peak = item->score;
    }
  }
  int average = 0;
  if (!rows.empty()) {
    average = static_cast<int>(total / static_cast<long long>(rows.size()));
  }
  return "STATS count=" + std::to_string(rows.size()) +
         " scanned=" + std::to_string(scanned) +
         " alerts=" + std::to_string(store.alerts) +
         " tampered=" + std::to_string(tampered) +
         " threshold=" + std::to_string(store.threshold) +
         " avg=" + std::to_string(average) +
         " median=" + std::to_string(medianOf(scores)) +
         " max=" + std::to_string(peak) +
         " undo=" + std::to_string(store.history.size());
}

}  // namespace ss
