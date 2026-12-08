#include "common.hpp"

namespace engine {
using namespace std;

vector<string> lex_split(const string &line) {
  vector<string> out;
  string current;
  for (size_t index = 0; index < line.size(); ++index) {
    char ch = line[index];
    bool blank = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' ||
                 ch == '\f';
    if (blank) {
      if (!current.empty()) {
        out.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    out.push_back(current);
  }
  return out;
}

string lex_command(const vector<string> &tokens) {
  if (tokens.empty()) {
    return "";
  }
  string name = tokens[0];
  for (size_t index = 0; index < name.size(); ++index) {
    name[index] = static_cast<char>(toupper(static_cast<unsigned char>(name[index])));
  }
  return name;
}

bool lex_parse_int(const string &token, i64 &out) {
  if (token.empty()) {
    return false;
  }
  size_t pos = 0;
  bool negative = false;
  if (token[0] == '+' || token[0] == '-') {
    negative = token[0] == '-';
    pos = 1;
  }
  if (pos >= token.size()) {
    return false;
  }
  const i64 ceiling = 100000000000000000LL;
  i64 value = 0;
  for (; pos < token.size(); ++pos) {
    char ch = token[pos];
    if (ch < '0' || ch > '9') {
      return false;
    }
    if (value >= ceiling) {
      value = ceiling;
      continue;
    }
    value = value * 10 + static_cast<i64>(ch - '0');
    if (value > ceiling) {
      value = ceiling;
    }
  }
  out = negative ? -value : value;
  return true;
}

bool lex_in_range(i64 value, i64 low, i64 high) {
  return value >= low && value <= high;
}

static bool id_char(char ch) {
  if (ch >= 'a' && ch <= 'z') {
    return true;
  }
  if (ch >= 'A' && ch <= 'Z') {
    return true;
  }
  if (ch >= '0' && ch <= '9') {
    return true;
  }
  return ch == '_' || ch == '-';
}

bool lex_valid_id(const string &token) {
  if (token.empty() || token.size() > kIdMaxLen) {
    return false;
  }
  for (size_t index = 0; index < token.size(); ++index) {
    if (!id_char(token[index])) {
      return false;
    }
  }
  return true;
}

string lex_kind(const string &token) {
  string kind = token;
  for (size_t index = 0; index < kind.size(); ++index) {
    kind[index] = static_cast<char>(toupper(static_cast<unsigned char>(kind[index])));
  }
  return kind;
}

}  // namespace engine
