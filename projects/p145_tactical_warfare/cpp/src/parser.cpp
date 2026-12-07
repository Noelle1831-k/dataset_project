#include "app.hpp"

#include <cctype>
#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
  std::vector<std::string> tokens;
  std::istringstream stream(line);
  std::string tok;
  while (stream >> tok) {
    tokens.push_back(tok);
  }
  return tokens;
}

bool isInt(const std::string &tok) {
  if (tok.empty()) {
    return false;
  }
  std::size_t i = 0;
  if (tok[0] == '-' || tok[0] == '+') {
    i = 1;
    if (tok.size() == 1) {
      return false;
    }
  }
  while (i < tok.size()) {
    if (!std::isdigit(static_cast<unsigned char>(tok[i]))) {
      return false;
    }
    i += 1;
  }
  return true;
}

bool parseUInt(const std::string &tok, long long &out) {
  if (tok.empty() || tok[0] == '-') {
    return false;
  }
  if (!isInt(tok)) {
    return false;
  }
  std::size_t i = (tok[0] == '+') ? 1 : 0;
  long long value = 0;
  while (i < tok.size()) {
    if (value > 100000000000000000LL) {
      value = 1000000000000000000LL;
    } else {
      value = value * 10 + (tok[i] - '0');
    }
    i += 1;
  }
  out = value;
  return true;
}

int parseSide(const std::string &tok) {
  if (tok == "*") {
    return -1;
  }
  long long value = 0;
  if (!parseUInt(tok, value) || value > 1) {
    return -2;
  }
  return static_cast<int>(value);
}

int parseKind(const std::string &tok) {
  if (tok == "*") {
    return -1;
  }
  long long value = 0;
  if (!parseUInt(tok, value) || value > 2) {
    return -2;
  }
  return static_cast<int>(value);
}

bool validId(const std::string &tok) {
  if (tok.empty() || tok.size() > 16) {
    return false;
  }
  std::size_t i = 0;
  while (i < tok.size()) {
    char ch = tok[i];
    if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
      return false;
    }
    i += 1;
  }
  return true;
}

bool inBounds(long long value, long long lo, long long hi) {
  return value >= lo && value <= hi;
}

int chebyshev(int x0, int y0, int x1, int y1) {
  int dx = x0 > x1 ? x0 - x1 : x1 - x0;
  int dy = y0 > y1 ? y0 - y1 : y1 - y0;
  return dx > dy ? dx : dy;
}

bool checkArity(const std::vector<std::string> &tokens, std::size_t expected) {
  return tokens.size() == expected + 1;
}
