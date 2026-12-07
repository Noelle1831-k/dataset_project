#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& raw) {
  vector<string> tokens;
  istringstream stream(raw);
  string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  return tokens;
}

string engine::commandOf(const vector<string>& tokens) {
  if (tokens.empty()) {
    throw LexError("SYNTAX");
  }
  string command = tokens.front();
  for (char& ch : command) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  return command;
}

void engine::requireArity(const vector<string>& args, size_t count) {
  if (args.size() != count) {
    throw LexError("SYNTAX");
  }
}

i64 engine::decodeInt(const string& token) {
  bool negative = token.size() > 1 && token[0] == '-';
  string body = negative ? token.substr(1) : token;
  if (body.empty() || body.size() > 9) {
    throw LexError("SYNTAX");
  }
  for (char ch : body) {
    if (!isdigit(static_cast<unsigned char>(ch))) {
      throw LexError("SYNTAX");
    }
  }
  return static_cast<i64>(stoll(token));
}

i64 engine::boundedInt(const string& token, i64 low, i64 high) {
  i64 value = decodeInt(token);
  if (value < low || value > high) {
    throw LexError("RANGE");
  }
  return value;
}

pair<string, string> engine::splitPair(const string& token) {
  size_t at = token.find('=');
  if (at == string::npos || at == 0 || at + 1 == token.size()) {
    throw LexError("SYNTAX");
  }
  string key = token.substr(0, at);
  for (char& ch : key) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return make_pair(key, token.substr(at + 1));
}
