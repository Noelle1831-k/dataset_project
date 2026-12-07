#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
  vector<string> tokens;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && isspace((unsigned char)line[index])) {
      index += 1;
    }
    size_t start = index;
    while (index < line.size() && !isspace((unsigned char)line[index])) {
      index += 1;
    }
    if (index > start) {
      tokens.push_back(line.substr(start, index - start));
    }
  }
  return tokens;
}

bool parse_integer(const string &text, long long &out) {
  if (text.empty()) {
    return false;
  }
  size_t index = 0;
  long long sign = 1;
  if (text.size() > 1 && (text[0] == '+' || text[0] == '-')) {
    sign = text[0] == '-' ? -1 : 1;
    index = 1;
  }
  if (index >= text.size()) {
    return false;
  }
  long long total = 0;
  while (index < text.size()) {
    char ch = text[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    total = total * 10 + (ch - '0');
    if (total > 10000000000LL) {
      return false;
    }
    index += 1;
  }
  out = sign * total;
  return true;
}

bool parse_positive(const string &text, int &out) {
  long long value = 0;
  if (!parse_integer(text, value)) {
    return false;
  }
  if (value < 1 || value > MAX_ID) {
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

bool parse_loc(const string &text, int &out) {
  long long value = 0;
  if (!parse_integer(text, value)) {
    return false;
  }
  if (value < 0 || value > MAX_LOC) {
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

bool parse_kind(const string &text, string &out) {
  if (text == "module" || text == "class" || text == "function") {
    out = text;
    return true;
  }
  return false;
}

bool is_name(const string &text) {
  if (text.empty() || text.size() > 32) {
    return false;
  }
  for (size_t index = 0; index < text.size(); index += 1) {
    char ch = text[index];
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    bool extra = ch == '_' || ch == '.' || ch == '-';
    if (!letter && !digit && !extra) {
      return false;
    }
  }
  return true;
}
