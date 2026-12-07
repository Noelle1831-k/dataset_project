#include "app.hpp"

#include <sstream>

namespace eff {

std::vector<std::string> tokenize(const std::string &line) {
  std::vector<std::string> tokens;
  std::istringstream stream(line);
  std::string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  return tokens;
}

bool parseInt(const std::string &token, long long &out) {
  if (token.empty()) {
    return false;
  }
  std::size_t pos = 0;
  long long sign = 1;
  if (token[0] == '-') {
    sign = -1;
    pos = 1;
  } else if (token[0] == '+') {
    pos = 1;
  }
  if (pos >= token.size()) {
    return false;
  }
  long long value = 0;
  while (pos < token.size()) {
    char ch = token[pos];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + static_cast<long long>(ch - '0');
    if (value > INT_CEIL) {
      return false;
    }
    pos += 1;
  }
  out = value == 0 ? 0 : sign * value;
  return true;
}

bool validId(const std::string &token) {
  if (token.size() < 1 || token.size() > static_cast<std::size_t>(MAX_ID)) {
    return false;
  }
  for (std::size_t i = 0; i < token.size(); ++i) {
    char ch = token[i];
    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) {
      continue;
    }
    if (ch == '_' || ch == '-') {
      continue;
    }
    return false;
  }
  return true;
}

bool validName(const std::string &token) {
  if (token.size() < 1 || token.size() > static_cast<std::size_t>(MAX_NAME)) {
    return false;
  }
  for (std::size_t i = 0; i < token.size(); ++i) {
    int code = static_cast<int>(static_cast<unsigned char>(token[i]));
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

std::string fieldOf(const std::string &token) {
  if (token == "n" || token == "ops" || token == "space") {
    return token;
  }
  return std::string();
}

bool inMetricBounds(const std::string &field, long long value) {
  if (field == "n") {
    return value >= 1 && value <= MAX_N;
  }
  if (field == "ops") {
    return value >= 0 && value <= MAX_OPS;
  }
  if (field == "space") {
    return value >= 0 && value <= MAX_SPACE;
  }
  return false;
}

}  // namespace eff
