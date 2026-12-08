#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static bool lex_is_space(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

vector<Token> lex_split(const string &line) {
  vector<Token> tokens;
  size_t index = 0;
  const size_t length = line.size();
  while (index < length) {
    while (index < length && lex_is_space(line[index])) {
      index += 1;
    }
    if (index >= length) {
      break;
    }
    const size_t start = index;
    while (index < length && !lex_is_space(line[index])) {
      index += 1;
    }
    Token token;
    token.raw = line.substr(start, index - start);
    const size_t eq = token.raw.find('=');
    if (eq == string::npos) {
      token.key = token.raw;
      token.has_value = false;
    } else {
      token.key = token.raw.substr(0, eq);
      token.value = token.raw.substr(eq + 1);
      token.has_value = true;
    }
    tokens.push_back(token);
  }
  return tokens;
}

void lex_args(const vector<Token> &tokens, string &command,
              unordered_map<string, string> &params) {
  command.clear();
  params.clear();
  for (const Token &token : tokens) {
    if (token.has_value) {
      params[lex_lower(token.key)] = token.value;
    } else if (command.empty()) {
      command = lex_upper(token.raw);
    }
  }
}

bool lex_i64(const string &text, i64 &out) {
  if (text.empty()) {
    return false;
  }
  size_t index = 0;
  bool negative = false;
  if (text[0] == '+' || text[0] == '-') {
    negative = text[0] == '-';
    index = 1;
  }
  if (index >= text.size()) {
    return false;
  }
  i64 value = 0;
  for (; index < text.size(); index += 1) {
    const char ch = text[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    const int digit = ch - '0';
    if (value > (kI64Max - digit) / 10) {
      return false;
    }
    value = value * 10 + digit;
  }
  out = negative ? -value : value;
  return true;
}

i64 lex_idiv(i64 a, i64 b) {
  if (b == 0) {
    return 0;
  }
  return a / b;
}

i64 lex_clamp(i64 value, i64 low, i64 high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

string lex_upper(const string &text) {
  string out = text;
  for (size_t index = 0; index < out.size(); index += 1) {
    if (out[index] >= 'a' && out[index] <= 'z') {
      out[index] = static_cast<char>(out[index] - 'a' + 'A');
    }
  }
  return out;
}

string lex_lower(const string &text) {
  string out = text;
  for (size_t index = 0; index < out.size(); index += 1) {
    if (out[index] >= 'A' && out[index] <= 'Z') {
      out[index] = static_cast<char>(out[index] - 'A' + 'a');
    }
  }
  return out;
}

}  // namespace engine
