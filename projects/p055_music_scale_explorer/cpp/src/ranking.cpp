#include "app.hpp"

static bool comesAfter(const Scale &left, const Scale &right) {
  if (left.plays != right.plays) {
    return left.plays < right.plays;
  }
  return left.id > right.id;
}

static std::vector<Scale> insertionSort(std::vector<Scale> arr) {
  int size = static_cast<int>(arr.size());
  int i = 1;
  while (i < size) {
    Scale cur = arr[static_cast<std::size_t>(i)];
    int j = i - 1;
    while (j >= 0 && comesAfter(arr[static_cast<std::size_t>(j)], cur)) {
      arr[static_cast<std::size_t>(j + 1)] = arr[static_cast<std::size_t>(j)];
      j -= 1;
    }
    arr[static_cast<std::size_t>(j + 1)] = cur;
    i += 1;
  }
  return arr;
}

int topK(const Store &store, int k, std::vector<std::string> &lines) {
  lines.clear();
  std::vector<Scale> ordered = insertionSort(store.slots);
  int limit = k;
  if (limit > static_cast<int>(ordered.size())) {
    limit = static_cast<int>(ordered.size());
  }
  int rank = 1;
  while (rank <= limit) {
    const Scale &scale = ordered[static_cast<std::size_t>(rank - 1)];
    lines.push_back("TOP " + std::to_string(rank) + " " + scale.id + " " +
                    std::to_string(scale.plays));
    rank += 1;
  }
  lines.push_back("END " + std::to_string(limit));
  return limit;
}
