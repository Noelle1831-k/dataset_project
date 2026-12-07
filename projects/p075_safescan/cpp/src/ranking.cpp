#include "app.hpp"

namespace ss {

static std::vector<Item*> rankRows(Store& store) {
  std::vector<Item*> rows = sortedItems(store);
  std::sort(rows.begin(), rows.end(), [](const Item* left, const Item* right) {
    if (left->score != right->score) {
      return left->score > right->score;
    }
    return left->id < right->id;
  });
  return rows;
}

std::string cmdRank(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 1)) {
    return "ERR SYNTAX";
  }
  long long limitValue = 0;
  ParseStatus status = parseBounded(tokens[0], 1, 1000000, limitValue);
  if (status == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (status == PARSE_RANGE) {
    return "ERR RANGE";
  }
  std::vector<Item*> rows = rankRows(store);
  size_t returned = rows.size();
  if (static_cast<size_t>(limitValue) < returned) {
    returned = static_cast<size_t>(limitValue);
  }
  std::string out = "RANK " + std::to_string(returned);
  size_t pos = 1;
  size_t index = 0;
  while (index < returned) {
    Item* item = rows[index];
    out += "\nR " + std::to_string(pos) + " " + std::to_string(item->id) + " " +
           std::to_string(item->score);
    pos += 1;
    index += 1;
  }
  return out;
}

}  // namespace ss
