#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool is_space(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

string upper_copy(const string &text) {
  string out = text;
  for (size_t i = 0; i < out.size(); ++i) {
    if (out[i] >= 'a' && out[i] <= 'z') {
      out[i] = static_cast<char>(out[i] - 'a' + 'A');
    }
  }
  return out;
}

vector<string> split_tokens(const string &line) {
  vector<string> tokens;
  string current;
  for (size_t i = 0; i < line.size(); ++i) {
    const char ch = line[i];
    if (is_space(ch)) {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
      continue;
    }
    current.push_back(ch);
  }
  if (!current.empty()) {
    tokens.push_back(current);
  }
  return tokens;
}

bool key_ok(const string &key) {
  if (key.empty()) {
    return false;
  }
  for (size_t i = 0; i < key.size(); ++i) {
    const char ch = key[i];
    if (!(ch >= 'a' && ch <= 'z') && ch != '_') {
      return false;
    }
  }
  return true;
}

}  // namespace

Request::Request() : blank(false) {}

bool Request::has(const string &key) const {
  for (size_t i = 0; i < fields.size(); ++i) {
    if (fields[i].first == key) {
      return true;
    }
  }
  return false;
}

string Request::value(const string &key) const {
  for (size_t i = 0; i < fields.size(); ++i) {
    if (fields[i].first == key) {
      return fields[i].second;
    }
  }
  return string();
}

bool lex_digits(const string &text) {
  if (text.empty()) {
    return false;
  }
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
  }
  return true;
}

bool lex_valid_word(const string &text) {
  if (text.empty()) {
    return false;
  }
  for (size_t i = 0; i < text.size(); ++i) {
    const char ch = text[i];
    const bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    const bool digit = ch >= '0' && ch <= '9';
    if (!alpha && !digit && ch != '_' && ch != ':' && ch != '-') {
      return false;
    }
  }
  return true;
}

StatusCode lex_split(const string &line, Request &req, string &err) {
  req = Request();
  const vector<string> tokens = split_tokens(line);
  if (tokens.empty()) {
    req.blank = true;
    return ST_OK;
  }
  req.verb = upper_copy(tokens[0]);
  for (size_t i = 1; i < tokens.size(); ++i) {
    const string &chunk = tokens[i];
    const size_t eq = chunk.find('=');
    if (eq == string::npos || eq == 0) {
      err = "SYNTAX";
      return ST_BAD_ARG;
    }
    const string key = chunk.substr(0, eq);
    const string value = chunk.substr(eq + 1);
    if (!key_ok(key) || value.find('=') != string::npos) {
      err = "SYNTAX";
      return ST_BAD_ARG;
    }
    if (req.has(key)) {
      err = "DUP_KEY";
      return ST_BAD_ARG;
    }
    req.fields.push_back(make_pair(key, value));
  }
  return ST_OK;
}

namespace {

StatusCode parse_i64(const string &text, i64 &out, string &err) {
  if (text.empty()) {
    err = "BAD_INT";
    return ST_BAD_ARG;
  }
  bool negative = false;
  size_t start = 0;
  if (text[0] == '+' || text[0] == '-') {
    negative = text[0] == '-';
    start = 1;
  }
  if (start >= text.size() || !lex_digits(text.substr(start))) {
    err = "BAD_INT";
    return ST_BAD_ARG;
  }
  i64 value = 0;
  for (size_t i = start; i < text.size(); ++i) {
    const i64 digit = static_cast<i64>(text[i] - '0');
    if (value > 4000000000000000000LL) {
      continue;
    }
    value = value * 10 + digit;
  }
  out = negative ? -value : value;
  return ST_OK;
}

}  // namespace

StatusCode lex_req_int(const Request &req, const string &key, i64 &out, string &err) {
  if (!req.has(key)) {
    err = "MISSING_" + upper_copy(key);
    return ST_BAD_ARG;
  }
  return parse_i64(req.value(key), out, err);
}

StatusCode lex_opt_int(const Request &req, const string &key, i64 fallback, i64 &out,
                       string &err) {
  if (!req.has(key)) {
    out = fallback;
    return ST_OK;
  }
  return parse_i64(req.value(key), out, err);
}

StatusCode lex_req_word(const Request &req, const string &key, string &out, string &err) {
  if (!req.has(key)) {
    err = "MISSING_" + upper_copy(key);
    return ST_BAD_ARG;
  }
  const string text = req.value(key);
  if (!lex_valid_word(text)) {
    err = "BAD_WORD";
    return ST_BAD_ARG;
  }
  out = text;
  return ST_OK;
}

StatusCode lex_opt_word(const Request &req, const string &key, string &out, string &err) {
  if (!req.has(key)) {
    out.clear();
    return ST_OK;
  }
  return lex_req_word(req, key, out, err);
}

StatusCode lex_req_enum(const Request &req, const string &key, const vector<string> &allowed,
                        string &out, string &err) {
  if (!req.has(key)) {
    err = "MISSING_" + upper_copy(key);
    return ST_BAD_ARG;
  }
  const string token = upper_copy(req.value(key));
  for (size_t i = 0; i < allowed.size(); ++i) {
    if (allowed[i] == token) {
      out = token;
      return ST_OK;
    }
  }
  err = "BAD_ENUM";
  return ST_BAD_ARG;
}

StatusCode lex_opt_enum(const Request &req, const string &key, const vector<string> &allowed,
                        const string &fallback, string &out, string &err) {
  if (!req.has(key)) {
    out = fallback;
    return ST_OK;
  }
  return lex_req_enum(req, key, allowed, out, err);
}

}  // namespace engine
