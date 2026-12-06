#include "app.hpp"

// Tokenizer and strict argument validators for the MealBox protocol.

bool parse_int_token(const std::string &tok, long long &out) {
  if (tok.size() == 0) {
    return false;
  }
  std::size_t index = 0;
  long long sign = 1;
  if (tok[0] == '-') {
    sign = -1;
    index = 1;
  }
  if (index >= tok.size()) {
    return false;
  }
  long long value = 0;
  while (index < tok.size()) {
    char ch = tok[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
    if (value > INT_LIMIT) {
      return false;
    }
    index += 1;
  }
  out = value * sign;
  return true;
}

bool is_valid_name(const std::string &tok) {
  if (tok.size() < 1 || tok.size() > static_cast<std::size_t>(NAME_LIMIT)) {
    return false;
  }
  for (std::size_t i = 0; i < tok.size(); i += 1) {
    char ch = tok[i];
    bool digit = ch >= '0' && ch <= '9';
    bool lower = ch >= 'a' && ch <= 'z';
    bool upper = ch >= 'A' && ch <= 'Z';
    if (digit || lower || upper || ch == '_' || ch == '-') {
      continue;
    }
    return false;
  }
  return true;
}

bool in_range(long long value, long long low, long long high) {
  if (value < low) {
    return false;
  }
  return value <= high;
}

std::vector<std::string> split_command(const std::string &line) {
  std::vector<std::string> toks;
  std::size_t index = 0;
  while (index < line.size()) {
    if (std::isspace(static_cast<unsigned char>(line[index])) != 0) {
      index += 1;
      continue;
    }
    std::string token;
    while (index < line.size() &&
           std::isspace(static_cast<unsigned char>(line[index])) == 0) {
      token.push_back(line[index]);
      index += 1;
    }
    toks.push_back(token);
  }
  if (toks.size() > 0) {
    for (std::size_t i = 0; i < toks[0].size(); i += 1) {
      toks[0][i] = static_cast<char>(
          std::toupper(static_cast<unsigned char>(toks[0][i])));
    }
  }
  return toks;
}

bool check_arity(const std::vector<std::string> &toks, std::size_t expected) {
  return toks.size() == expected;
}
