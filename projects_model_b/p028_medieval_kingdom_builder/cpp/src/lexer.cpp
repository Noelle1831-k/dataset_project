#include "common.hpp"

#include <cctype>

using namespace std;

namespace engine {

namespace {

bool lower_word(const string& text) {
  if (text.empty()) {
    return false;
  }
  for (size_t index = 0; index < text.size(); ++index) {
    if (text[index] < 'a' || text[index] > 'z') {
      return false;
    }
  }
  return true;
}

bool upper_word(const string& text) {
  if (text.empty()) {
    return false;
  }
  for (size_t index = 0; index < text.size(); ++index) {
    if (text[index] < 'A' || text[index] > 'Z') {
      return false;
    }
  }
  return true;
}

}  // namespace

vector<string> split_ws(const string& line) {
  vector<string> tokens;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) != 0) {
      ++index;
    }
    size_t start = index;
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) == 0) {
      ++index;
    }
    if (index > start) {
      tokens.push_back(line.substr(start, index - start));
    }
  }
  return tokens;
}

bool is_blank(const string& line) {
  for (size_t index = 0; index < line.size(); ++index) {
    if (isspace(static_cast<unsigned char>(line[index])) == 0) {
      return false;
    }
  }
  return true;
}

bool decode_int(const string& raw, i64& out) {
  if (raw.empty()) {
    return false;
  }
  size_t start = 0;
  bool negative = false;
  if (raw[0] == '-') {
    negative = true;
    start = 1;
  }
  size_t digits = raw.size() - start;
  if (digits == 0 || digits > 9) {
    return false;
  }
  i64 value = 0;
  for (size_t index = start; index < raw.size(); ++index) {
    char ch = raw[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + static_cast<i64>(ch - '0');
  }
  if (negative) {
    value = -value;
  }
  if (value < -MAX_ARG_VALUE || value > MAX_ARG_VALUE) {
    return false;
  }
  out = value;
  return true;
}

ParsedLine parse_line(const string& line) {
  ParsedLine result;
  vector<string> tokens = split_ws(line);
  if (tokens.empty()) {
    result.error = "EMPTY";
    return result;
  }
  result.verb = tokens[0];
  for (size_t index = 1; index < tokens.size(); ++index) {
    const string& token = tokens[index];
    size_t cut = token.find('=');
    if (cut == string::npos) {
      result.error = "SYNTAX";
      result.pairs.clear();
      return result;
    }
    string key = token.substr(0, cut);
    if (!lower_word(key) || result.pairs.count(key) > 0) {
      result.error = "SYNTAX";
      result.pairs.clear();
      return result;
    }
    result.pairs[key] = token.substr(cut + 1);
  }
  if (!upper_word(result.verb)) {
    result.error = "SYNTAX";
    result.verb.clear();
    result.pairs.clear();
  }
  return result;
}

bool int_arg(const ArgMap& pairs, const string& key, i64& out, string& error) {
  ArgMap::const_iterator found = pairs.find(key);
  if (found == pairs.end()) {
    error = "BAD_ARG";
    return false;
  }
  if (!decode_int(found->second, out)) {
    error = "BAD_VALUE";
    return false;
  }
  return true;
}

bool opt_int_arg(const ArgMap& pairs, const string& key, i64& out, string& error) {
  ArgMap::const_iterator found = pairs.find(key);
  if (found == pairs.end()) {
    return true;
  }
  if (!decode_int(found->second, out)) {
    error = "BAD_VALUE";
    return false;
  }
  return true;
}

bool word_arg(const ArgMap& pairs, const string& key, string& out, string& error,
              size_t max_len) {
  ArgMap::const_iterator found = pairs.find(key);
  if (found == pairs.end()) {
    error = "BAD_ARG";
    return false;
  }
  if (found->second.empty() || found->second.size() > max_len ||
      !lower_word(found->second)) {
    error = "BAD_VALUE";
    return false;
  }
  out = found->second;
  return true;
}

}  // namespace engine
