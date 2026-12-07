#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
  std::vector<std::string> parts;
  std::string current;
  size_t i = 0;
  while (i < line.size()) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      if (!current.empty()) {
        parts.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
    i += 1;
  }
  if (!current.empty()) {
    parts.push_back(current);
  }
  return parts;
}

bool parseInt(const std::string &tok, int &out) {
  size_t n = tok.size();
  if (n == 0) {
    return false;
  }
  size_t i = 0;
  int sign = 1;
  if (tok[0] == '-') {
    sign = -1;
    i = 1;
  } else if (tok[0] == '+') {
    i = 1;
  }
  if (i >= n) {
    return false;
  }
  long value = 0;
  size_t digits = 0;
  while (i < n) {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
    if (value > 1000000000L) {
      return false;
    }
    digits += 1;
    i += 1;
  }
  if (digits == 0) {
    return false;
  }
  out = static_cast<int>(sign * value);
  return true;
}

bool inRange(int value, int lo, int hi) {
  if (value < lo) {
    return false;
  }
  return value <= hi;
}

bool parseWord(const std::string &tok, int maxLen, std::string &out) {
  int size = static_cast<int>(tok.size());
  if (size == 0 || size > maxLen) {
    return false;
  }
  for (int i = 0; i < size; i += 1) {
    char ch = tok[i];
    if (ch < '!' || ch > '~') {
      return false;
    }
  }
  out = tok;
  return true;
}

bool parseId(const std::string &tok, int &out) {
  int value = 0;
  if (!parseInt(tok, value)) {
    return false;
  }
  if (!inRange(value, 1, 999999)) {
    return false;
  }
  out = value;
  return true;
}
