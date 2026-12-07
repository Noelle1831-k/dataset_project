#include "app.hpp"

static bool is_space(char ch) {
  if (ch == ' ' || ch == '\t' || ch == '\r') {
    return true;
  }
  if (ch == '\n' || ch == '\v' || ch == '\f') {
    return true;
  }
  return false;
}

std::vector<std::string> split_fields(const std::string &line) {
  std::vector<std::string> fields;
  std::string current;
  for (std::size_t i = 0; i < line.size(); ++i) {
    char ch = line[i];
    if (is_space(ch)) {
      if (!current.empty()) {
        fields.push_back(current);
        current.clear();
      }
      continue;
    }
    current.push_back(ch);
  }
  if (!current.empty()) {
    fields.push_back(current);
  }
  return fields;
}

bool parse_int(const std::string &token, int lo, int hi, int &out) {
  if (token.empty() || token.size() > 12) {
    return false;
  }
  std::size_t start = 0;
  if (token[0] == '-') {
    start = 1;
  }
  if (start >= token.size()) {
    return false;
  }
  long long value = 0;
  for (std::size_t i = start; i < token.size(); ++i) {
    char ch = token[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
  }
  if (start == 1) {
    value = -value;
  }
  if (value < lo || value > hi) {
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

bool valid_ident(const std::string &token) {
  if (token.empty() || token.size() > static_cast<std::size_t>(MAX_IDENT_LEN)) {
    return false;
  }
  for (std::size_t i = 0; i < token.size(); ++i) {
    char ch = token[i];
    if (ch >= 'a' && ch <= 'z') {
      continue;
    }
    if (ch >= 'A' && ch <= 'Z') {
      continue;
    }
    if (ch >= '0' && ch <= '9') {
      continue;
    }
    if (ch == '_' || ch == '-') {
      continue;
    }
    return false;
  }
  return true;
}
