#include "app.hpp"

namespace ss {

static bool isSpaceChar(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

std::vector<std::string> splitTokens(const std::string& line) {
  std::vector<std::string> tokens;
  std::string current;
  for (char ch : line) {
    if (isSpaceChar(ch)) {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    tokens.push_back(current);
  }
  return tokens;
}

ParseStatus parseBounded(const std::string& token, long long low, long long high, long long& out) {
  out = 0;
  if (token.empty()) {
    return PARSE_SYNTAX;
  }
  size_t start = 0;
  long long sign = 1;
  if (token[0] == '+' || token[0] == '-') {
    start = 1;
    if (token[0] == '-') {
      sign = -1;
    }
  }
  if (start == token.size()) {
    return PARSE_SYNTAX;
  }
  long long value = 0;
  for (size_t i = start; i < token.size(); ++i) {
    char ch = token[i];
    if (ch < '0' || ch > '9') {
      return PARSE_SYNTAX;
    }
    value = value * 10 + (ch - '0');
    if (value > 1000000000000LL) {
      return PARSE_RANGE;
    }
  }
  value *= sign;
  if (value < low || value > high) {
    return PARSE_RANGE;
  }
  out = value;
  return PARSE_OK;
}

std::string normalizeKind(const std::string& token) {
  std::string kind = token;
  for (char& ch : kind) {
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 'a' + 'A');
    }
  }
  if (kind == "FILE" || kind == "APP" || kind == "SYS") {
    return kind;
  }
  return "";
}

std::string normalizeHash(const std::string& token) {
  if (token.size() < 4 || token.size() > 16) {
    return "";
  }
  std::string digest = token;
  for (char& ch : digest) {
    if (ch >= 'A' && ch <= 'F') {
      ch = static_cast<char>(ch - 'A' + 'a');
    }
    bool hex = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f');
    if (!hex) {
      return "";
    }
  }
  return digest;
}

bool hasArity(const std::vector<std::string>& tokens, size_t expected) {
  return tokens.size() == expected;
}

}  // namespace ss
