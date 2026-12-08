#include "common.hpp"

using namespace std;

namespace engine {

vector<string> lex_split_words(const string &line) {
  // Split on ASCII whitespace, dropping empty chunks.
  vector<string> words;
  string current;
  for (char ch : line) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      if (!current.empty()) {
        words.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    words.push_back(current);
  }
  return words;
}

Line lex_parse_line(const string &line) {
  // Decode a verb plus key=value field map, rejecting malformed tokens.
  vector<string> words = lex_split_words(line);
  if (words.empty()) {
    throw Error("BAD_SYNTAX");
  }
  Line out;
  out.verb = words[0];
  for (char &ch : out.verb) {
    ch = static_cast<char>(toupper(ch));
  }
  for (char ch : out.verb) {
    if (!isalpha(static_cast<unsigned char>(ch))) {
      throw Error("BAD_SYNTAX");
    }
  }
  for (size_t index = 1; index < words.size(); ++index) {
    const string &word = words[index];
    size_t eq = word.find('=');
    if (eq == string::npos || eq == 0 || eq + 1 == word.size()) {
      throw Error("BAD_SYNTAX");
    }
    string key = word.substr(0, eq);
    for (char &ch : key) {
      ch = static_cast<char>(tolower(ch));
    }
    if (out.fields.find(key) != out.fields.end()) {
      throw Error("BAD_SYNTAX");
    }
    out.fields[key] = word.substr(eq + 1);
  }
  return out;
}

i64 lex_int(const string &raw, i64 lo, i64 hi) {
  // Decode a strictly decimal integer inside the inclusive [lo, hi] band.
  if (raw.empty()) {
    throw Error("BAD_SYNTAX");
  }
  size_t start = 0;
  if (raw[0] == '+' || raw[0] == '-') {
    start = 1;
  }
  if (start == raw.size()) {
    throw Error("BAD_SYNTAX");
  }
  for (size_t index = start; index < raw.size(); ++index) {
    if (!isdigit(static_cast<unsigned char>(raw[index]))) {
      throw Error("BAD_SYNTAX");
    }
  }
  i64 value = 0;
  i64 sign = (raw[0] == '-') ? -1 : 1;
  for (size_t index = start; index < raw.size(); ++index) {
    value = value * 10 + (raw[index] - '0');
    if (value > 1000000000000LL) {
      throw Error("BAD_SYNTAX");
    }
  }
  value *= sign;
  if (value < lo || value > hi) {
    throw Error("BAD_RANGE");
  }
  return value;
}

string lex_text(const string &raw, bool allow_dash) {
  // Validate a printable ASCII token, optionally mapping "-" to empty.
  if (raw.size() > 96) {
    throw Error("BAD_SYNTAX");
  }
  for (char ch : raw) {
    int code = static_cast<int>(static_cast<unsigned char>(ch));
    if (code < 33 || code > 126) {
      throw Error("BAD_SYNTAX");
    }
  }
  if (raw == "-") {
    if (allow_dash) {
      return string();
    }
    throw Error("EMPTY_FIELD");
  }
  return raw;
}

string lex_style(const string &raw) {
  // Normalize and validate a style token against the fixed enum list.
  string token = raw;
  for (char &ch : token) {
    ch = static_cast<char>(toupper(ch));
  }
  const vector<string> &names = style_names();
  for (const string &name : names) {
    if (token == name) {
      return token;
    }
  }
  throw Error("BAD_STYLE");
}

vector<string> lex_tags(const string &raw) {
  // Decode a comma separated tag list into lowercase unique tokens.
  if (raw == "-") {
    return vector<string>();
  }
  vector<string> parts;
  string current;
  for (char ch : raw) {
    if (ch == ',') {
      parts.push_back(current);
      current.clear();
    } else {
      current.push_back(ch);
    }
  }
  parts.push_back(current);
  if (parts.size() > 8) {
    throw Error("BAD_TAGS");
  }
  vector<string> tags;
  for (const string &part : parts) {
    if (part.empty()) {
      throw Error("BAD_TAGS");
    }
    string tag = part;
    for (char &ch : tag) {
      ch = static_cast<char>(tolower(ch));
    }
    if (tag.size() > 24) {
      throw Error("BAD_TAGS");
    }
    for (char ch : tag) {
      if (!isalnum(static_cast<unsigned char>(ch))) {
        throw Error("BAD_TAGS");
      }
    }
    bool seen = false;
    for (const string &known : tags) {
      if (known == tag) {
        seen = true;
        break;
      }
    }
    if (!seen) {
      tags.push_back(tag);
    }
  }
  return tags;
}

}  // namespace engine
