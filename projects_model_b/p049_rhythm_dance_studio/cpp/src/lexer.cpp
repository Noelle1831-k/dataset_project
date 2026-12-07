#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string upperAscii(const string& text) {
  string out = text;
  for (char& ch : out) {
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 32);
    }
  }
  return out;
}

vector<string> splitLine(const string& raw) {
  vector<string> tokens;
  istringstream stream(raw);
  string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  return tokens;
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

bool parseInteger(const string& token, i64 low, i64 high, i64& value, string& code) {
  if (!isDigits(token)) {
    code = "ARG_TYPE";
    return false;
  }
  i64 parsed = 0;
  for (char ch : token) {
    parsed = parsed * 10 + static_cast<i64>(ch - '0');
    if (parsed > high) {
      break;
    }
  }
  if (parsed < low || parsed > high) {
    code = "ARG_RANGE";
    return false;
  }
  value = parsed;
  return true;
}

bool validId(const string& token) {
  if (token.size() < 1 || token.size() > 16) {
    return false;
  }
  for (char ch : token) {
    bool digit = ch >= '0' && ch <= '9';
    bool upper = ch >= 'A' && ch <= 'Z';
    bool lower = ch >= 'a' && ch <= 'z';
    if (!(digit || upper || lower || ch == '_')) {
      return false;
    }
  }
  return true;
}

Decoded decode(const vector<string>& tokens) {
  Decoded result;
  result.cmd = upperAscii(tokens[0]);
  static const set<string> commands = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
                                       "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
  auto found = commands.find(result.cmd);
  if (found == commands.end()) {
    result.code = "UNKNOWN_CMD";
    return result;
  }
  size_t arity = 0;
  if (result.cmd == "REGISTER") {
    arity = 4;
  } else if (result.cmd == "UPDATE") {
    arity = 3;
  } else if (result.cmd == "REMOVE" || result.cmd == "ROLLBACK" ||
             result.cmd == "LEADERBOARD") {
    arity = 1;
  } else if (result.cmd == "FILTER") {
    arity = 3;
  }
  if (tokens.size() - 1 != arity) {
    result.code = "SYNTAX";
    return result;
  }
  result.args.assign(tokens.begin() + 1, tokens.end());
  result.ok = true;
  return result;
}
}  // namespace engine
