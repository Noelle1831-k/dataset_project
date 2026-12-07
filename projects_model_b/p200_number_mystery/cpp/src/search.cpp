#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::search_matches(const Entry& entry, i64 minimum, i64 maximum,
                            const string& parity) {
  if (entry.value < minimum || entry.value > maximum) {
    return false;
  }
  if (parity == "any") {
    return true;
  }
  const bool is_even = entry.value % 2 == 0;
  if (parity == "even") {
    return is_even;
  }
  return !is_even;
}

SearchResult engine::search_filter(const vector<Entry>& entries, i64 minimum,
                                   i64 maximum, const string& parity,
                                   const string& order, i64 top) {
  SearchResult result;
  for (const Entry& entry : entries) {
    if (search_matches(entry, minimum, maximum, parity)) {
      result.entries.push_back(entry);
    }
  }
  std::sort(result.entries.begin(), result.entries.end(),
            [&order](const Entry& left, const Entry& right) {
              if (left.value != right.value) {
                return order == "desc" ? left.value > right.value : left.value < right.value;
              }
              return left.ident < right.ident;
            });
  if (top > 0 && static_cast<i64>(result.entries.size()) > top) {
    result.entries.resize(static_cast<std::size_t>(top));
  }
  for (const Entry& entry : result.entries) {
    result.sum += entry.value;
  }
  result.top = top > 0 ? top : 0;
  return result;
}
