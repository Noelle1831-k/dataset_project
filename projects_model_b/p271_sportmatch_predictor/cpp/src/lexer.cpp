#include "common.hpp"

#include <cctype>

namespace engine {
using namespace std;

namespace {

const char *const kSports[] = {"SOCCER", "BASKETBALL", "TENNIS", "HOCKEY", "BASEBALL"};
const size_t kSportCount = sizeof(kSports) / sizeof(kSports[0]);

bool isIdChar(char ch) {
  if (ch >= 'a' && ch <= 'z') {
    return true;
  }
  if (ch >= 'A' && ch <= 'Z') {
    return true;
  }
  if (ch >= '0' && ch <= '9') {
    return true;
  }
  return ch == '-' || ch == '_';
}

}  // namespace

Tokens tokenizeLine(const string &line) {
  Tokens tokens;
  string current;
  for (char ch : line) {
    if (isspace(static_cast<unsigned char>(ch))) {
      if (!current.empty()) {
        tokens.args.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    tokens.args.push_back(current);
  }
  if (tokens.args.empty()) {
    return tokens;
  }
  tokens.verb = tokens.args.front();
  tokens.args.erase(tokens.args.begin());
  for (char &ch : tokens.verb) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  return tokens;
}

bool parseInteger(const string &token, i64 &value) {
  if (token.empty()) {
    return false;
  }
  string body = token;
  bool negative = false;
  if (body[0] == '+' || body[0] == '-') {
    negative = body[0] == '-';
    body = body.substr(1);
  }
  if (body.empty() || body.size() > 9) {
    return false;
  }
  i64 total = 0;
  for (char ch : body) {
    if (ch < '0' || ch > '9') {
      return false;
    }
    total = total * 10 + (ch - '0');
  }
  value = negative ? -total : total;
  return true;
}

bool boundedInteger(const string &token, i64 low, i64 high, i64 &value, string &code) {
  if (!parseInteger(token, value)) {
    code = "SYNTAX";
    return false;
  }
  if (value < low || value > high) {
    code = "BAD_NUMBER";
    return false;
  }
  return true;
}

bool validId(const string &token) {
  if (token.empty() || token.size() > 32) {
    return false;
  }
  for (char ch : token) {
    if (!isIdChar(ch)) {
      return false;
    }
  }
  return true;
}

bool validTeam(const string &token) {
  if (token.empty() || token.size() > 24) {
    return false;
  }
  for (char ch : token) {
    if (!isIdChar(ch) && ch != '.') {
      return false;
    }
  }
  return true;
}

bool decodeSport(const string &token, string &sport) {
  if (token.empty()) {
    return false;
  }
  string upper = token;
  for (char &ch : upper) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  for (size_t i = 0; i < kSportCount; ++i) {
    if (upper == kSports[i]) {
      sport = upper;
      return true;
    }
  }
  return false;
}

bool arityOk(const vector<string> &args, size_t expected) {
  return args.size() == expected;
}

}  // namespace engine
