#include "app.hpp"

#include <cctype>

using namespace std;

vector<string> tokenize(const string &line) {
  vector<string> tokens;
  size_t pos = 0;
  while (pos < line.size()) {
    while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
      pos += 1;
    }
    if (pos >= line.size()) {
      break;
    }
    size_t start = pos;
    while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
      pos += 1;
    }
    tokens.push_back(line.substr(start, pos - start));
  }
  return tokens;
}

static bool is_ascii_alnum(char ch) {
  if (ch >= 'a' && ch <= 'z') {
    return true;
  }
  if (ch >= 'A' && ch <= 'Z') {
    return true;
  }
  return ch >= '0' && ch <= '9';
}

bool is_name(const string &token) {
  if (token.empty() || token.size() > 31) {
    return false;
  }
  for (size_t index = 0; index < token.size(); index += 1) {
    char ch = token[index];
    if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

bool parse_int(const string &token, int low, int high, int &out) {
  if (token.empty() || token.size() > 12) {
    return false;
  }
  size_t pos = 0;
  int sign = 1;
  if (token[pos] == '-') {
    sign = -1;
    pos += 1;
  } else if (token[pos] == '+') {
    pos += 1;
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
  }
  value *= sign;
  if (value < low || value > high) {
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

string command_of(const vector<string> &tokens) {
  if (tokens.empty()) {
    return "";
  }
  string command = tokens[0];
  for (size_t index = 0; index < command.size(); index += 1) {
    if (command[index] >= 'a' && command[index] <= 'z') {
      command[index] = static_cast<char>(command[index] - 'a' + 'A');
    }
  }
  return command;
}

string join_ids(const vector<string> &ids) {
  if (ids.empty()) {
    return "-";
  }
  string joined;
  for (size_t index = 0; index < ids.size(); index += 1) {
    if (index > 0) {
      joined += ",";
    }
    joined += ids[index];
  }
  return joined;
}
