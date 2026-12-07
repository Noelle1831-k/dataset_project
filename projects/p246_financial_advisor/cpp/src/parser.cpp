#include "app.hpp"
#include <cctype>

// Line tokenizer and strict integer argument validation helpers.

vector<string> tokenize_line(const string &line) {
  vector<string> out;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
      i++;
    }
    if (i >= line.size()) {
      break;
    }
    size_t start = i;
    while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
      i++;
    }
    out.push_back(line.substr(start, i - start));
  }
  return out;
}

bool parse_int_token(const string &tok, long long &out) {
  if (tok.empty()) {
    return false;
  }
  int i = 0;
  if (tok[0] == '-') {
    i = 1;
  }
  if (i >= static_cast<int>(tok.size())) {
    return false;
  }
  long long sign = 1;
  if (tok[0] == '-') {
    sign = -1;
  }
  long long value = 0;
  while (i < static_cast<int>(tok.size())) {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
    i++;
  }
  out = sign * value;
  return true;
}

bool parse_non_negative_token(const string &tok, long long &out) {
  long long value = 0;
  if (!parse_int_token(tok, value)) {
    return false;
  }
  if (value < 0) {
    return false;
  }
  out = value;
  return true;
}

bool parse_bounds_token(const string &tok, long long lo, long long hi, long long &out) {
  long long value = 0;
  if (!parse_int_token(tok, value)) {
    return false;
  }
  if (value < lo || value > hi) {
    return false;
  }
  out = value;
  return true;
}

bool name_is_valid(const string &tok) {
  if (tok.size() < 1 || tok.size() > 24) {
    return false;
  }
  for (size_t i = 0; i < tok.size(); i++) {
    char ch = tok[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool upper = ch >= 'A' && ch <= 'Z';
    bool digit = ch >= '0' && ch <= '9';
    if (!(lower || upper || digit || ch == '_')) {
      return false;
    }
  }
  return true;
}

long long clamp_ll(long long value, long long lo, long long hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}
