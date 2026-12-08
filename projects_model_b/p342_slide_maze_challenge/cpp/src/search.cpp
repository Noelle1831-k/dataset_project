#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::passesFilter(const Record& row, i64 minimum, i64 maximum) {
  return row.score >= minimum && row.score <= maximum;
}

vector<Record> engine::filterAndRank(vector<Record> records, int top,
                                     i64 minimum, i64 maximum) {
  vector<Record> matched;
  for (const Record& row : records) {
    if (passesFilter(row, minimum, maximum)) {
      matched.push_back(row);
    }
  }
  std::sort(matched.begin(), matched.end(), [](const Record& a, const Record& b) {
    if (a.score != b.score) return a.score > b.score;
    if (a.ticks != b.ticks) return a.ticks < b.ticks;
    if (a.id != b.id) return a.id < b.id;
    return a.run < b.run;
  });
  if (matched.size() > static_cast<size_t>(top)) {
    matched.resize(static_cast<size_t>(top));
  }
  return matched;
}

vector<string> engine::scanLevels(const unordered_map<string, Level>& levels,
                                  int minimumStars) {
  vector<string> found;
  for (const auto& entry : levels) {
    if (entry.second.starCount() >= minimumStars) {
      found.push_back(entry.first);
    }
  }
  std::sort(found.begin(), found.end());
  return found;
}
