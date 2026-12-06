#include "app.hpp"

using namespace std;

vector<string> split_line(const string &line) {
  vector<string> tokens;
  size_t i = 0;
  while (i < line.size()) {
    if (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
      i += 1;
      continue;
    }
    size_t start = i;
    while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
      i += 1;
    }
    tokens.push_back(line.substr(start, i - start));
  }
  return tokens;
}

bool parse_int(const string &token, long long lo, long long hi, long long *out) {
  if (token.empty() || token.size() > 12) {
    return false;
  }
  size_t pos = 0;
  long long sign = 1;
  if (token[0] == '-' || token[0] == '+') {
    if (token[0] == '-') {
      sign = -1;
    }
    pos = 1;
  }
  if (pos >= token.size()) {
    return false;
  }
  long long value = 0;
  for (size_t i = pos; i < token.size(); i += 1) {
    char ch = token[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
  }
  value = sign * value;
  if (value < lo || value > hi) {
    return false;
  }
  *out = value;
  return true;
}

bool parse_id(const string &token, int *out) {
  long long value = 0;
  if (!parse_int(token, 1, MAX_ID, &value)) {
    return false;
  }
  *out = static_cast<int>(value);
  return true;
}

bool parse_word(const string &token, string *out) {
  if (token.empty() || token.size() > 16) {
    return false;
  }
  for (size_t i = 0; i < token.size(); i += 1) {
    if (token[i] == ' ' || token[i] == '\t') {
      return false;
    }
  }
  *out = token;
  return true;
}

string parse_category(const string &token) {
  static const char *names[] = {"city", "landmark", "food", "park", "transit", "hotel"};
  for (int i = 0; i < 6; i += 1) {
    if (token == names[i]) {
      return token;
    }
  }
  return "";
}

string parse_mode(const string &token) {
  static const char *names[] = {"walk", "bus", "train", "ferry"};
  for (int i = 0; i < 4; i += 1) {
    if (token == names[i]) {
      return token;
    }
  }
  return "";
}

bool parse_flag(const string &token, int *out) {
  if (token == "1") {
    *out = 1;
    return true;
  }
  if (token == "0") {
    *out = 0;
    return true;
  }
  return false;
}

bool parse_phone(const string &token, int *out) {
  long long value = 0;
  if (!parse_int(token, 0, MAX_PHONE, &value)) {
    return false;
  }
  *out = static_cast<int>(value);
  return true;
}
