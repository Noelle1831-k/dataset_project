#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

namespace {

i64 score_of(const Structure& item) {
  return SCORE_PER_LEVEL[item.kind] * item.level;
}

bool by_score(const Structure& left, const Structure& right) {
  if (score_of(left) != score_of(right)) {
    return score_of(left) > score_of(right);
  }
  if (left.level != right.level) {
    return left.level > right.level;
  }
  return left.sid < right.sid;
}

bool by_level(const Structure& left, const Structure& right) {
  if (left.level != right.level) {
    return left.level > right.level;
  }
  if (score_of(left) != score_of(right)) {
    return score_of(left) > score_of(right);
  }
  return left.sid < right.sid;
}

bool by_id(const Structure& left, const Structure& right) {
  return left.sid < right.sid;
}

}  // namespace

bool valid_sort(const string& mode) {
  return mode == "score" || mode == "level" || mode == "id";
}

vector<Structure> filter_structures(const vector<Structure>& items, int kind, i64 minlevel) {
  vector<Structure> selected;
  for (size_t index = 0; index < items.size(); ++index) {
    if (kind >= 0 && items[index].kind != kind) {
      continue;
    }
    if (items[index].level < minlevel) {
      continue;
    }
    selected.push_back(items[index]);
  }
  return selected;
}

vector<Structure> sort_structures(vector<Structure> items, const string& mode) {
  if (mode == "id") {
    sort(items.begin(), items.end(), by_id);
  } else if (mode == "level") {
    sort(items.begin(), items.end(), by_level);
  } else {
    sort(items.begin(), items.end(), by_score);
  }
  return items;
}

vector<Structure> top_k(const vector<Structure>& items, i64 limit) {
  if (limit < 1 || static_cast<i64>(items.size()) <= limit) {
    return items;
  }
  return vector<Structure>(items.begin(), items.begin() + static_cast<ptrdiff_t>(limit));
}

}  // namespace engine
