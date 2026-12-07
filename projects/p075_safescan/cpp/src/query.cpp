#include "app.hpp"

namespace ss {

static std::string formatShow(const Item& item) {
  return "SHOW " + std::to_string(item.id) + " KIND=" + item.kind +
         " SIZE=" + std::to_string(item.size) + " HASH=" + item.hash +
         " SCORE=" + std::to_string(item.score) + " STATUS=" + item.status +
         " TAMPERED=" + std::to_string(item.tampered) +
         " ALERTS=" + std::to_string(item.alerts);
}

std::string cmdShow(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 1)) {
    return "ERR SYNTAX";
  }
  long long idValue = 0;
  ParseStatus status = parseBounded(tokens[0], 1, 9999, idValue);
  if (status == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (status == PARSE_RANGE) {
    return "ERR ARG";
  }
  Item* item = findItem(store, static_cast<int>(idValue));
  if (item == nullptr) {
    return "ERR NOT_FOUND";
  }
  return formatShow(*item);
}

static std::string parseScope(const std::string& token) {
  std::string scope = token;
  for (char& ch : scope) {
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 'a' + 'A');
    }
  }
  if (scope == "ALL" || scope == "FILE" || scope == "APP" || scope == "SYS") {
    return scope;
  }
  return "";
}

static bool matches(const Item& item, const std::string& scope, int minScore) {
  if (scope != "ALL" && item.kind != scope) {
    return false;
  }
  return item.score >= minScore;
}

std::string cmdList(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 2)) {
    return "ERR SYNTAX";
  }
  std::string scope = parseScope(tokens[0]);
  if (scope.empty()) {
    return "ERR ARG";
  }
  long long minimum = 0;
  ParseStatus status = parseBounded(tokens[1], 0, 100, minimum);
  if (status == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (status == PARSE_RANGE) {
    return "ERR RANGE";
  }
  int minScore = static_cast<int>(minimum);
  std::vector<Item*> rows;
  for (Item* item : sortedItems(store)) {
    if (matches(*item, scope, minScore)) {
      rows.push_back(item);
    }
  }
  std::string out = "LIST " + std::to_string(rows.size());
  for (Item* item : rows) {
    out += "\nITEM " + std::to_string(item->id) + " " + item->kind + " " +
           std::to_string(item->score) + " " + item->status;
  }
  return out;
}

}  // namespace ss
