#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool is_space(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool is_digit(char ch) {
  return ch >= '0' && ch <= '9';
}

bool id_ok(const string &text) {
  if (text.empty() || text.size() > 16) {
    return false;
  }
  for (char ch : text) {
    bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    if (!alpha && !is_digit(ch) && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

}  // namespace

vector<string> tokenize(const string &line) {
  vector<string> tokens;
  string current;
  for (char ch : line) {
    if (is_space(ch)) {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    tokens.push_back(current);
  }
  return tokens;
}

Pairs split_pairs(const vector<string> &tokens) {
  Pairs pairs;
  for (const string &token : tokens) {
    size_t pos = token.find('=');
    if (pos == string::npos || pos == 0 || pos + 1 == token.size()) {
      throw ProtocolError("SYNTAX");
    }
    string key = token.substr(0, pos);
    string value = token.substr(pos + 1);
    if (pairs.count(key) != 0) {
      throw ProtocolError("SYNTAX");
    }
    pairs[key] = value;
  }
  return pairs;
}

void require_keys(const Pairs &pairs, const vector<string> &keys) {
  for (const string &key : keys) {
    if (pairs.count(key) == 0) {
      throw ProtocolError("ARG_COUNT");
    }
  }
}

void reject_unknown(const Pairs &pairs, const vector<string> &allowed) {
  for (const auto &item : pairs) {
    if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
      throw ProtocolError("SYNTAX");
    }
  }
}

i64 parse_int(const string &text, i64 lo, i64 hi, const string &code) {
  const i64 cap = 1000000000000000000LL;
  size_t pos = 0;
  bool negative = false;
  if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) {
    negative = text[pos] == '-';
    pos += 1;
  }
  if (pos >= text.size()) {
    throw ProtocolError(code);
  }
  i64 value = 0;
  for (; pos < text.size(); pos += 1) {
    char ch = text[pos];
    if (!is_digit(ch)) {
      throw ProtocolError(code);
    }
    i64 digit = static_cast<i64>(ch - '0');
    if (value > (cap - digit) / 10) {
      value = cap;
    } else {
      value = value * 10 + digit;
    }
  }
  if (negative) {
    value = -value;
  }
  if (value < lo || value > hi) {
    throw ProtocolError(code);
  }
  return value;
}

string parse_id(const string &text) {
  if (!id_ok(text)) {
    throw ProtocolError("BAD_ID");
  }
  return text;
}

}  // namespace engine
