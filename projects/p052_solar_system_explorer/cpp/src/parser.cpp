#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
  std::istringstream stream(line);
  std::vector<std::string> tokens;
  std::string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  return tokens;
}

bool parse_integer(const std::string &text, long long &out) {
  if (text.empty()) {
    return false;
  }
  std::size_t start = 0;
  bool negative = false;
  if (text[0] == '-') {
    negative = true;
    start = 1;
    if (text.size() == 1) {
      return false;
    }
  }
  std::size_t i = start;
  while (i < text.size()) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
    i += 1;
  }
  if (text.size() - start > 1 && text[start] == '0') {
    return false;
  }
  long long value = 0;
  for (i = start; i < text.size(); i += 1) {
    value = value * 10 + static_cast<long long>(text[i] - '0');
  }
  out = negative ? -value : value;
  return true;
}

bool parse_range(const std::string &text, int low, int high, int &out) {
  long long value = 0;
  if (!parse_integer(text, value)) {
    return false;
  }
  if (value < low || value > high) {
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

bool valid_id(const std::string &text) {
  if (text.size() < 1 || text.size() > 8) {
    return false;
  }
  if (text[0] < 'a' || text[0] > 'z') {
    return false;
  }
  for (std::size_t i = 1; i < text.size(); i += 1) {
    char ch = text[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !digit) {
      return false;
    }
  }
  return true;
}

bool parse_command(const std::string &line, std::string &name, std::vector<std::string> &args) {
  std::vector<std::string> tokens = tokenize(line);
  if (tokens.empty()) {
    return false;
  }
  name = tokens[0];
  args.assign(tokens.begin() + 1, tokens.end());
  return true;
}
