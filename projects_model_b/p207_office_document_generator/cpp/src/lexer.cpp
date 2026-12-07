#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool isIdChar(char ch) {
  return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
         (ch >= '0' && ch <= '9') || ch == '_';
}

void reject(Status status) { throw CliError{status}; }

}  // namespace

vector<string> engine::splitLine(const string &line) {
  size_t begin = 0;
  size_t end = line.size();
  while (begin < end && isspace(static_cast<unsigned char>(line[begin])) != 0) {
    begin += 1;
  }
  while (end > begin && isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
    end -= 1;
  }
  vector<string> tokens;
  string current;
  for (size_t index = begin; index < end; ++index) {
    if (line[index] == ' ') {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(line[index]);
    }
  }
  if (!current.empty()) {
    tokens.push_back(current);
  }
  return tokens;
}

string engine::toUpper(const string &text) {
  string out = text;
  for (char &ch : out) {
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 'a' + 'A');
    }
  }
  return out;
}

unordered_map<string, string> engine::parsePairs(
    const vector<string> &tokens, const vector<string> &allowed) {
  unordered_map<string, string> pairs;
  for (const string &token : tokens) {
    size_t eq = token.find('=');
    if (eq == string::npos || token.find('=', eq + 1) != string::npos) {
      reject(Status::Syntax);
    }
    string key = token.substr(0, eq);
    string value = token.substr(eq + 1);
    if (key.empty() || value.empty()) {
      reject(Status::Syntax);
    }
    if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
      reject(Status::Syntax);
    }
    if (pairs.count(key) != 0) {
      reject(Status::Syntax);
    }
    pairs[key] = value;
  }
  return pairs;
}

i64 engine::parseIntStrict(const string &raw, i64 low, i64 high) {
  if (raw.empty()) {
    reject(Status::BadArg);
  }
  i64 value = 0;
  for (char ch : raw) {
    if (ch < '0' || ch > '9') {
      reject(Status::BadArg);
    }
    value = value * 10 + (ch - '0');
    if (value > high) {
      reject(Status::BadArg);
    }
  }
  if (value < low || value > high) {
    reject(Status::BadArg);
  }
  return value;
}

string engine::parseId(const string &raw) {
  if (raw.empty() || raw.size() > 24) {
    reject(Status::BadArg);
  }
  for (char ch : raw) {
    if (!isIdChar(ch)) {
      reject(Status::BadArg);
    }
  }
  return raw;
}

string engine::requireKey(const unordered_map<string, string> &pairs,
                          const string &key) {
  auto it = pairs.find(key);
  if (it == pairs.end()) {
    reject(Status::Syntax);
  }
  return it->second;
}
