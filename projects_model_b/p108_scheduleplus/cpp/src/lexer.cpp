#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const size_t MAX_TOKENS = 24;

bool allowed_char(char ch) {
  const unsigned char code = static_cast<unsigned char>(ch);
  const bool letter = (code >= 'a' && code <= 'z') || (code >= 'A' && code <= 'Z');
  const bool digit = code >= '0' && code <= '9';
  return letter || digit || ch == '_' || ch == '-';
}

}  // namespace

Frame engine::lex_decode(const string &line) {
  Frame frame;
  istringstream stream(line);
  vector<string> parts;
  string token;
  while (stream >> token) {
    parts.push_back(token);
  }
  if (parts.empty()) {
    return frame;
  }
  frame.blank = false;
  frame.command = parts.front();
  for (char &ch : frame.command) {
    ch = static_cast<char>(::toupper(static_cast<unsigned char>(ch)));
  }
  frame.tokens.assign(parts.begin() + 1, parts.end());
  return frame;
}

i64 engine::lex_integer(const string &raw, int low, int high) {
  if (raw.empty()) {
    throw Failure{Status::BadArg};
  }
  size_t offset = 0;
  if (raw[0] == '+' || raw[0] == '-') {
    offset = 1;
  }
  if (offset >= raw.size()) {
    throw Failure{Status::BadArg};
  }
  for (size_t index = offset; index < raw.size(); ++index) {
    const char ch = raw[index];
    if (ch < '0' || ch > '9') {
      throw Failure{Status::BadArg};
    }
  }
  errno = 0;
  char *end = nullptr;
  const i64 value = strtoll(raw.c_str(), &end, 10);
  if (end == nullptr || *end != '\0' || value < low || value > high) {
    throw Failure{Status::BadArg};
  }
  return value;
}

PairMap engine::lex_pairs(const vector<string> &tokens, const set<string> &allowed) {
  PairMap pairs;
  if (tokens.size() > MAX_TOKENS) {
    throw Failure{Status::Syntax};
  }
  for (const string &token : tokens) {
    if (count(token.begin(), token.end(), '=') != 1) {
      throw Failure{Status::Syntax};
    }
    const size_t split = token.find('=');
    const string key = token.substr(0, split);
    const string value = token.substr(split + 1);
    if (key.empty() || value.empty()) {
      throw Failure{Status::Syntax};
    }
    if (allowed.count(key) == 0) {
      throw Failure{Status::BadArg};
    }
    if (pairs.has(key)) {
      throw Failure{Status::Syntax};
    }
    pairs.put(key, value);
  }
  return pairs;
}

bool engine::lex_id(const string &value) {
  if (value.empty() || value.size() > 12) {
    return false;
  }
  for (const char ch : value) {
    if (!allowed_char(ch)) {
      return false;
    }
  }
  return true;
}

bool engine::lex_label(const string &value, size_t limit) {
  if (value.empty() || value.size() > limit) {
    return false;
  }
  for (const char ch : value) {
    if (ch < 33 || ch > 126 || ch == '=') {
      return false;
    }
  }
  return true;
}
