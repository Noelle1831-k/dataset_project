#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool ranked(const Row &left, const Row &right) {
  if (left.value != right.value) {
    return left.value > right.value;
  }
  return left.key < right.key;
}

vector<string> split_colon(const string &text) {
  vector<string> parts;
  size_t start = 0;
  while (true) {
    size_t stop = text.find(':', start);
    if (stop == string::npos) {
      parts.push_back(text.substr(start));
      return parts;
    }
    parts.push_back(text.substr(start, stop - start));
    start = stop + 1;
  }
}
}  // namespace

Period engine::parse_period(const string &text) {
  Period spec;
  if (text == "all") {
    spec.mode = "all";
    spec.lo = 0;
    spec.hi = kMaxDay;
    spec.n = 0;
    return spec;
  }
  if (text.rfind("range:", 0) == 0) {
    vector<string> parts = split_colon(text);
    if (parts.size() != 3) {
      throw Failure{"BAD_ARG"};
    }
    i64 low = decode_int(parts[1], 0, kMaxDay);
    i64 high = decode_int(parts[2], 0, kMaxDay);
    if (low > high) {
      throw Failure{"BAD_ARG"};
    }
    spec.mode = "range";
    spec.lo = low;
    spec.hi = high;
    return spec;
  }
  if (text.rfind("tail:", 0) == 0) {
    spec.mode = "tail";
    spec.n = decode_int(text.substr(5), 1, kMaxDay);
    return spec;
  }
  throw Failure{"BAD_ARG"};
}

vector<Entry> engine::select_entries(const std::unordered_map<string, Entry> &entries,
                                     const Period &spec) {
  i64 low = spec.lo;
  i64 high = spec.hi;
  if (spec.mode == "tail") {
    if (entries.empty()) {
      return {};
    }
    i64 newest = 0;
    for (const auto &slot : entries) {
      if (slot.second.day > newest) {
        newest = slot.second.day;
      }
    }
    low = newest - spec.n + 1;
    if (low < 0) {
      low = 0;
    }
    high = newest;
  }
  vector<Entry> selected;
  for (const auto &slot : entries) {
    if (slot.second.day >= low && slot.second.day <= high) {
      selected.push_back(slot.second);
    }
  }
  return selected;
}

vector<Row> engine::spend_rows(const std::unordered_map<string, Entry> &entries) {
  std::map<string, i64> totals;
  for (const auto &slot : entries) {
    if (slot.second.kind == "expense") {
      totals[slot.second.cat] += slot.second.amt;
    }
  }
  vector<Row> rows;
  for (const auto &slot : totals) {
    Row row;
    row.key = slot.first;
    row.value = slot.second;
    rows.push_back(row);
  }
  std::sort(rows.begin(), rows.end(), ranked);
  return rows;
}

vector<Row> engine::util_rows(const Registry &registry) {
  vector<Row> rows;
  for (const auto &slot : registry.budgets) {
    Row row;
    row.key = slot.first;
    row.value = util_bp(registry.category_spend(slot.first), slot.second.limit);
    rows.push_back(row);
  }
  std::sort(rows.begin(), rows.end(), ranked);
  return rows;
}

vector<Row> engine::funded_rows(const Registry &registry) {
  vector<Row> rows;
  for (const auto &slot : registry.goals) {
    Row row;
    row.key = slot.first;
    row.value = slot.second.funded;
    rows.push_back(row);
  }
  std::sort(rows.begin(), rows.end(), ranked);
  return rows;
}

vector<Row> engine::top_k(vector<Row> rows, i64 requested) {
  i64 keep = clamp_top(requested, static_cast<i64>(rows.size()));
  rows.resize(static_cast<size_t>(keep));
  return rows;
}
