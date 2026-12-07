#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
  vector<string> parts;
  string cur;
  for (size_t i = 0; i < line.size(); i += 1) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      if (!cur.empty()) {
        parts.push_back(cur);
        cur.clear();
      }
    } else {
      cur.push_back(ch);
    }
  }
  if (!cur.empty()) {
    parts.push_back(cur);
  }
  return parts;
}

bool isInt(const string &tok) {
  if (tok.empty()) {
    return false;
  }
  size_t start = 0;
  if (tok[0] == '+' || tok[0] == '-') {
    start = 1;
  }
  if (start >= tok.size()) {
    return false;
  }
  if (tok.size() - start > 9) {
    return false;
  }
  for (size_t i = start; i < tok.size(); i += 1) {
    if (tok[i] < '0' || tok[i] > '9') {
      return false;
    }
  }
  return true;
}

long long parseIntTok(const string &tok) {
  size_t start = 0;
  int sign = 1;
  if (tok[0] == '-') {
    sign = -1;
    start = 1;
  } else if (tok[0] == '+') {
    start = 1;
  }
  long long value = 0;
  for (size_t i = start; i < tok.size(); i += 1) {
    value = value * 10 + (tok[i] - '0');
  }
  return sign * value;
}

bool parseIntArg(const vector<string> &tokens, int idx, long long lo, long long hi, long long &out) {
  if (idx < 0 || idx >= static_cast<int>(tokens.size())) {
    return false;
  }
  const string &tok = tokens[static_cast<size_t>(idx)];
  if (!isInt(tok)) {
    return false;
  }
  long long val = parseIntTok(tok);
  if (val < lo || val > hi) {
    return false;
  }
  out = val;
  return true;
}

bool validId(const string &tok) {
  if (tok.empty() || tok.size() > 24) {
    return false;
  }
  for (size_t i = 0; i < tok.size(); i += 1) {
    char ch = tok[i];
    bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
    bool digit = ch >= '0' && ch <= '9';
    if (!alpha && !digit && ch != '_') {
      return false;
    }
  }
  return true;
}

bool validKind(const string &tok) {
  if (tok == "player" || tok == "alien") {
    return true;
  }
  if (tok == "boss") {
    return true;
  }
  return tok == "powerup";
}
