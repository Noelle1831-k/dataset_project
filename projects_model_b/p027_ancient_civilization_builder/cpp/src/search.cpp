#include "common.hpp"

namespace engine {
using namespace std;

vector<Structure> searchFilter(const vector<Structure> &items, const string *type,
                               const int *minLevel) {
  vector<Structure> kept;
  for (const Structure &st : items) {
    if (type != nullptr && st.type != *type) {
      continue;
    }
    if (minLevel != nullptr && st.level < *minLevel) {
      continue;
    }
    kept.push_back(st);
  }
  return kept;
}

static i64 sortValue(const Structure &st, const string &sortKey, int era) {
  if (sortKey == "level") {
    return st.level;
  }
  if (sortKey == "score") {
    return domStructureValue(st);
  }
  if (sortKey == "output") {
    return domOutputTotal(st, era);
  }
  return 0;
}

vector<Structure> searchSort(vector<Structure> items, const string &sortKey, const string &order,
                             int era) {
  bool descending = order == "desc";
  sort(items.begin(), items.end(), [&](const Structure &left, const Structure &right) {
    if (sortKey == "id") {
      if (left.id != right.id) {
        return descending ? left.id > right.id : left.id < right.id;
      }
      return false;
    }
    i64 leftKey = sortValue(left, sortKey, era);
    i64 rightKey = sortValue(right, sortKey, era);
    if (leftKey != rightKey) {
      return descending ? leftKey > rightKey : leftKey < rightKey;
    }
    return left.id < right.id;
  });
  return items;
}

vector<Structure> searchTop(vector<Structure> items, int k) {
  if (k <= 0 || static_cast<size_t>(k) >= items.size()) {
    return items;
  }
  items.resize(static_cast<size_t>(k));
  return items;
}

string searchRow(const Structure &st, int era) {
  return "ROW id=" + st.id + " type=" + st.type + " level=" + to_string(st.level) +
         " output=" + to_string(domOutputTotal(st, era)) +
         " value=" + to_string(domStructureValue(st));
}

vector<string> searchKeys() {
  return {"id", "level", "score", "output"};
}

vector<string> searchOrders() {
  return {"asc", "desc"};
}

}  // namespace engine
