#include "common.hpp"

namespace engine {

std::vector<std::string> splitTokens(const std::string &line) {
  std::vector<std::string> tokens;
  std::size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) != 0) {
      index += 1;
    }
    std::size_t start = index;
    while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) == 0) {
      index += 1;
    }
    if (index > start) {
      tokens.push_back(line.substr(start, index - start));
    }
  }
  return tokens;
}

bool isIdentifier(const std::string &token) {
  if (token.empty() || token.size() > MAX_ID_LEN) {
    return false;
  }
  for (std::size_t index = 0; index < token.size(); index += 1) {
    char ch = token[index];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !digit && ch != '_') {
      return false;
    }
  }
  char first = token[0];
  return (first >= 'a' && first <= 'z') || (first >= '0' && first <= '9');
}

LexResult decodeInt(const std::string &token, i64 low, i64 high) {
  LexResult result;
  if (token.empty()) {
    result.code = Status::Empty;
    return result;
  }
  std::size_t start = 0;
  if (token[0] == '+' || token[0] == '-') {
    start = 1;
  }
  if (start >= token.size()) {
    result.code = Status::BadArg;
    return result;
  }
  for (std::size_t index = start; index < token.size(); index += 1) {
    if (token[index] < '0' || token[index] > '9') {
      result.code = Status::BadArg;
      return result;
    }
  }
  std::string body = token.substr(start);
  if (body.size() > 12) {
    result.code = Status::BadArg;
    return result;
  }
  i64 value = 0;
  for (char ch : body) {
    value = value * 10 + static_cast<i64>(ch - '0');
  }
  if (token[0] == '-') {
    value = -value;
  }
  if (value < low || value > high) {
    result.code = Status::BadArg;
    return result;
  }
  result.code = Status::Ok;
  result.value = value;
  return result;
}

namespace {

const std::map<std::string, std::vector<std::size_t>> &arityTable() {
  static const std::map<std::string, std::vector<std::size_t>> table = {
      {"REGISTER", {2}}, {"SPEND", {2}},  {"ADJUST", {2}}, {"REMOVE", {1}},
      {"ROLLBACK", {1}}, {"FILTER", {1, 2, 3}}, {"REPORT", {0}}, {"EXIT", {0}},
      {"QUIT", {0}},
  };
  return table;
}

const std::map<std::string, std::string> &usageTable() {
  static const std::map<std::string, std::string> table = {
      {"REGISTER", "REGISTER <id> <limit>"}, {"SPEND", "SPEND <id> <amount>"},
      {"ADJUST", "ADJUST <id> <delta>"},     {"REMOVE", "REMOVE <id>"},
      {"ROLLBACK", "ROLLBACK <steps>"},      {"FILTER", "FILTER <mode> [min_bps] [max_bps]"},
      {"REPORT", "REPORT"},
  };
  return table;
}

}  // namespace

bool isKnown(const std::string &head) {
  return arityTable().find(head) != arityTable().end();
}

bool arityOk(const std::string &head, std::size_t nargs) {
  auto entry = arityTable().find(head);
  if (entry == arityTable().end()) {
    return false;
  }
  const std::vector<std::size_t> &allowed = entry->second;
  return std::find(allowed.begin(), allowed.end(), nargs) != allowed.end();
}

std::string usageOf(const std::string &head) {
  auto entry = usageTable().find(head);
  if (entry == usageTable().end()) {
    return head;
  }
  return entry->second;
}

}  // namespace engine
