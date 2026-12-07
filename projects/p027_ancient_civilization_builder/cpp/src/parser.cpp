#include "app.hpp"

using namespace std;

static bool is_space(char ch) {
  if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
    return true;
  }
  return false;
}

vector<string> tokenize_line(const string &line) {
  vector<string> tokens;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && is_space(line[index])) {
      index += 1;
    }
    if (index >= line.size()) {
      break;
    }
    size_t start = index;
    while (index < line.size() && !is_space(line[index])) {
      index += 1;
    }
    tokens.push_back(line.substr(start, index - start));
  }
  return tokens;
}

bool parse_integer(const string &token, long long &out) {
  if (token.empty()) {
    return false;
  }
  size_t pos = 0;
  bool negative = false;
  if (token[0] == '-' || token[0] == '+') {
    negative = token[0] == '-';
    pos = 1;
  }
  if (pos >= token.size()) {
    return false;
  }
  long long value = 0;
  for (; pos < token.size(); pos += 1) {
    char ch = token[pos];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
    if (value > 1000000000000LL) {
      return false;
    }
  }
  if (negative) {
    value = -value;
  }
  out = value;
  return true;
}

bool parse_uint(const string &token, long long low, long long high, long long &out) {
  long long value = 0;
  if (!parse_integer(token, value)) {
    return false;
  }
  if (value < low || value > high) {
    return false;
  }
  out = value;
  return true;
}

int kind_from_token(const string &token) {
  string upper;
  for (size_t i = 0; i < token.size(); i += 1) {
    char ch = token[i];
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 'a' + 'A');
    }
    upper.push_back(ch);
  }
  if (upper == "HOUSE") {
    return KIND_HOUSE;
  }
  if (upper == "TEMPLE") {
    return KIND_TEMPLE;
  }
  if (upper == "MARKET") {
    return KIND_MARKET;
  }
  return -1;
}

const char *kind_name(int kind) {
  if (kind == KIND_HOUSE) {
    return "HOUSE";
  }
  if (kind == KIND_TEMPLE) {
    return "TEMPLE";
  }
  if (kind == KIND_MARKET) {
    return "MARKET";
  }
  return "UNKNOWN";
}
