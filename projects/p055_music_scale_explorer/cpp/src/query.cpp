#include "app.hpp"

static bool listKeyLess(const Scale &left, const Scale &right) {
  int leftCount = left.degreeCount();
  int rightCount = right.degreeCount();
  if (leftCount != rightCount) {
    return leftCount < rightCount;
  }
  if (left.name != right.name) {
    return left.name < right.name;
  }
  return left.id < right.id;
}

int listScales(const Store &store, int low, int high,
               std::vector<std::string> &lines) {
  lines.clear();
  std::vector<Scale> picked;
  for (std::size_t i = 0; i < store.slots.size(); i += 1) {
    const Scale &scale = store.slots[i];
    int count = scale.degreeCount();
    if (count < low) {
      continue;
    }
    if (count > high) {
      continue;
    }
    picked.push_back(scale);
  }
  std::sort(picked.begin(), picked.end(), listKeyLess);
  for (std::size_t i = 0; i < picked.size(); i += 1) {
    const Scale &scale = picked[i];
    std::string row = "SCALE " + scale.id + " " + scale.name + " " +
                      std::to_string(scale.root) + " " +
                      std::to_string(scale.degreeCount()) + " " +
                      std::to_string(scale.span()) + " " +
                      std::to_string(scale.plays);
    lines.push_back(row);
  }
  lines.push_back("END " + std::to_string(picked.size()));
  return static_cast<int>(picked.size());
}
