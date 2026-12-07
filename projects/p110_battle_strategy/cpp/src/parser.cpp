#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
  vector<string> tokens;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && isspace((unsigned char)line[i])) {
      i += 1;
    }
    if (i >= line.size()) {
      break;
    }
    size_t start = i;
    while (i < line.size() && !isspace((unsigned char)line[i])) {
      i += 1;
    }
    tokens.push_back(line.substr(start, i - start));
  }
  return tokens;
}

bool parseNumber(const string &text, int *out) {
  if (text.empty() || text.size() > 12) {
    return false;
  }
  size_t start = 0;
  if (text[0] == '-') {
    if (text.size() == 1) {
      return false;
    }
    start = 1;
  }
  size_t i = start;
  while (i < text.size()) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
    i += 1;
  }
  long long value = 0;
  for (size_t k = start; k < text.size(); k += 1) {
    value = value * 10 + (text[k] - '0');
  }
  if (start == 1) {
    value = -value;
  }
  if (value < -1000000LL || value > 1000000LL) {
    return false;
  }
  *out = (int)value;
  return true;
}

bool parsePositive(const string &text, int *out) {
  int value = 0;
  if (!parseNumber(text, &value) || value <= 0) {
    return false;
  }
  *out = value;
  return true;
}

bool parseNonNegative(const string &text, int *out) {
  int value = 0;
  if (!parseNumber(text, &value) || value < 0) {
    return false;
  }
  *out = value;
  return true;
}

bool validName(const string &text) {
  if (text.empty() || text.size() > 31) {
    return false;
  }
  size_t i = 0;
  while (i < text.size()) {
    char ch = text[i];
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return false;
    }
    i += 1;
  }
  return true;
}
