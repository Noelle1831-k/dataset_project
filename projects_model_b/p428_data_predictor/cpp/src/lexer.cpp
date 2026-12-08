#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
  vector<string> tokens;
  size_t pos = 0;
  while (pos < line.size()) {
    while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) pos += 1;
    if (pos >= line.size()) break;
    size_t start = pos;
    while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) pos += 1;
    tokens.push_back(line.substr(start, pos - start));
  }
  return tokens;
}

bool engine::splitPairs(const vector<string> &tokens, vector<pair<string, string>> &out) {
  out.clear();
  for (const string &token : tokens) {
    size_t eq = token.find('=');
    if (eq == string::npos || token.find('=', eq + 1) != string::npos) return false;
    string key = token.substr(0, eq);
    string value = token.substr(eq + 1);
    if (key.empty() || value.empty()) return false;
    out.push_back(std::make_pair(key, value));
  }
  return true;
}

bool engine::parseIntStrict(const string &text, i64 low, i64 high, i64 &out) {
  if (text.empty() || text.size() > 13) return false;
  size_t start = text[0] == '-' ? 1 : 0;
  if (start >= text.size()) return false;
  for (size_t pos = start; pos < text.size(); pos += 1) {
    if (!isdigit(static_cast<unsigned char>(text[pos]))) return false;
  }
  if (text.size() - start > 12) return false;
  errno = 0;
  long long value = strtoll(text.c_str(), nullptr, 10);
  if (value < low || value > high) return false;
  out = static_cast<i64>(value);
  return true;
}

bool engine::validIdent(const string &text, size_t limit) {
  if (text.empty() || text.size() > limit) return false;
  if (!isalnum(static_cast<unsigned char>(text[0]))) return false;
  for (size_t pos = 0; pos < text.size(); pos += 1) {
    char ch = text[pos];
    if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
  }
  return true;
}

bool engine::parseRow(const string &text, vector<i64> &out) {
  out.clear();
  size_t start = 0;
  while (true) {
    size_t comma = text.find(',', start);
    string part = comma == string::npos ? text.substr(start) : text.substr(start, comma - start);
    i64 value = 0;
    if (!parseIntStrict(part, -1000, 1000, value)) return false;
    out.push_back(value);
    if (out.size() > static_cast<size_t>(kMaxFeatures)) return false;
    if (comma == string::npos) break;
    start = comma + 1;
    if (start >= text.size()) return false;
  }
  return !out.empty();
}

bool engine::hasExactKeys(const vector<pair<string, string>> &pairs, const vector<string> &required) {
  if (pairs.size() != required.size()) return false;
  for (const string &key : required) {
    int seen = 0;
    for (const auto &pair : pairs) {
      if (pair.first == key) seen += 1;
    }
    if (seen != 1) return false;
  }
  for (const auto &pair : pairs) {
    if (std::find(required.begin(), required.end(), pair.first) == required.end()) return false;
  }
  return true;
}

string engine::valueOf(const vector<pair<string, string>> &pairs, const string &key) {
  for (const auto &pair : pairs) {
    if (pair.first == key) return pair.second;
  }
  return string();
}
