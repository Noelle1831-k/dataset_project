#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool isIdentChar(char ch) {
  return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
         (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool isDigits(const string& token) {
  if (token.empty()) {
    return false;
  }
  for (char ch : token) {
    if (ch < '0' || ch > '9') {
      return false;
    }
  }
  return true;
}

string decodeIdent(const string& token, size_t max_length) {
  if (token.empty() || token.size() > max_length) {
    throw ProtocolError("ARG");
  }
  for (char ch : token) {
    if (!isIdentChar(ch)) {
      throw ProtocolError("ARG");
    }
  }
  return token;
}

}  // namespace

vector<string> engine::tokenize(const string& line) {
  vector<string> tokens;
  size_t pos = 0;
  while (pos < line.size()) {
    while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
      pos += 1;
    }
    if (pos >= line.size()) {
      break;
    }
    size_t start = pos;
    while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
      pos += 1;
    }
    tokens.push_back(line.substr(start, pos - start));
    if (tokens.size() > 64) {
      throw ProtocolError("SYNTAX");
    }
  }
  return tokens;
}

i64 engine::parseUint(const string& token, i64 low, i64 high) {
  if (!isDigits(token) || token.size() > 12) {
    throw ProtocolError("ARG");
  }
  i64 value = 0;
  for (char ch : token) {
    value = value * 10 + static_cast<i64>(ch - '0');
  }
  if (value < low || value > high) {
    throw ProtocolError("ARG");
  }
  return value;
}

string engine::parseId(const string& token) {
  return decodeIdent(token, 15);
}

string engine::parseSource(const string& token) {
  return decodeIdent(token, 31);
}

map<string, string> engine::parsePairs(const vector<string>& tokens,
                               const vector<string>& allowed) {
  map<string, string> pairs;
  for (const string& token : tokens) {
    size_t equals = token.find('=');
    if (equals == string::npos || equals == 0 ||
        token.find('=', equals + 1) != string::npos) {
      throw ProtocolError("SYNTAX");
    }
    string key = token.substr(0, equals);
    string value = token.substr(equals + 1);
    if (value.empty() || find(allowed.begin(), allowed.end(), key) == allowed.end()) {
      throw ProtocolError("SYNTAX");
    }
    if (pairs.find(key) != pairs.end()) {
      throw ProtocolError("DUPLICATE");
    }
    pairs[key] = value;
  }
  return pairs;
}

void engine::requireFields(const map<string, string>& pairs, const vector<string>& names) {
  for (const string& name : names) {
    if (pairs.find(name) == pairs.end()) {
      throw ProtocolError("ARG");
    }
  }
}
