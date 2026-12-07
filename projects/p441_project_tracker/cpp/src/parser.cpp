#include "app.hpp"

const long long kIntMax = 1000000000LL;

vector<string> split_line(const string &line) {
  vector<string> toks;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) {
      i += 1;
    }
    if (i >= line.size()) {
      break;
    }
    size_t start = i;
    while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
      i += 1;
    }
    toks.push_back(line.substr(start, i - start));
  }
  return toks;
}

bool valid_name(const string &tok, size_t maxlen) {
  if (tok.size() < 1 || tok.size() > maxlen) {
    return false;
  }
  for (size_t i = 0; i < tok.size(); i += 1) {
    char ch = tok[i];
    bool upper = ch >= 'A' && ch <= 'Z';
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!(upper || lower || digit || ch == '_')) {
      return false;
    }
  }
  return true;
}

bool valid_id(const string &tok) {
  return valid_name(tok, 8);
}

bool valid_project(const string &tok) {
  return valid_name(tok, 10);
}

bool valid_assignee(const string &tok) {
  return valid_name(tok, 12);
}

bool valid_status(const string &tok) {
  return status_index(tok) >= 0;
}

bool parse_int_strict(const string &tok, long long &out) {
  if (tok.size() == 0) {
    return false;
  }
  size_t i = 0;
  bool neg = false;
  if (tok[0] == '-') {
    neg = true;
    i = 1;
  } else if (tok[0] == '+') {
    i = 1;
  }
  if (i >= tok.size()) {
    return false;
  }
  long long acc = 0;
  while (i < tok.size()) {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    long long digit = ch - '0';
    if (acc > (kIntMax - digit) / 10) {
      return false;
    }
    acc = acc * 10 + digit;
    i += 1;
  }
  out = neg ? -acc : acc;
  return true;
}

bool parse_range(const string &tok, int lo, int hi, int &out) {
  long long value = 0;
  if (!parse_int_strict(tok, value)) {
    return false;
  }
  if (value < lo || value > hi) {
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

int status_index(const string &tok) {
  if (tok == "TODO") {
    return 0;
  }
  if (tok == "DOING") {
    return 1;
  }
  if (tok == "DONE") {
    return 2;
  }
  return -1;
}
