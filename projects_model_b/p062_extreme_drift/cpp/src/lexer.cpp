#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const map<string, int> kArity = {
    {"INIT", 3},   {"REGISTER", 5}, {"RUN", 6},     {"TUNE", 4},
    {"INSPECT", 2}, {"FILTER", 3},  {"LEADERBOARD", 2}, {"STATS", 1},
    {"ROLLBACK", 2}, {"EXIT", 1},   {"QUIT", 1},
};

constexpr size_t kTokenLimit = 64;
constexpr unsigned long long kMagnitudeLimit = 1000000000000000000ULL;

}  // namespace

vector<string> engine::tokenize(const string &line) {
  vector<string> tokens;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) != 0) {
      index += 1;
    }
    const size_t start = index;
    while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) == 0) {
      index += 1;
    }
    if (index > start) {
      tokens.push_back(line.substr(start, index - start));
    }
  }
  return tokens;
}

int engine::arity_for(const string &head) {
  const auto found = kArity.find(head);
  if (found == kArity.end()) {
    return -1;
  }
  return found->second;
}

void engine::check_arity(const vector<string> &tokens) {
  if (tokens.size() > kTokenLimit) {
    throw LexError(Status::Syntax);
  }
  const int want = arity_for(tokens[0]);
  if (want >= 0 && static_cast<int>(tokens.size()) != want) {
    throw LexError(Status::Syntax);
  }
}

i64 engine::parse_integer(const string &token, i64 lo, i64 hi) {
  size_t start = 0;
  bool negative = false;
  if (!token.empty() && token[0] == '-') {
    negative = true;
    start = 1;
  } else if (!token.empty() && token[0] == '+') {
    throw LexError(Status::BadArg);
  }
  const size_t length = token.size() - start;
  if (length == 0 || length > 19) {
    throw LexError(Status::BadArg);
  }
  unsigned long long magnitude = 0;
  for (size_t index = start; index < token.size(); index += 1) {
    const char ch = token[index];
    if (ch < '0' || ch > '9') {
      throw LexError(Status::BadArg);
    }
    magnitude = magnitude * 10ULL + static_cast<unsigned long long>(ch - '0');
  }
  if (magnitude > kMagnitudeLimit) {
    throw LexError(Status::BadArg);
  }
  const i64 value = negative ? -static_cast<i64>(magnitude) : static_cast<i64>(magnitude);
  if (value < lo || value > hi) {
    throw LexError(Status::Range);
  }
  return value;
}

i64 engine::parse_unsigned(const string &token, i64 lo, i64 hi) {
  if (!token.empty() && (token[0] == '-' || token[0] == '+')) {
    throw LexError(Status::BadArg);
  }
  return parse_integer(token, lo, hi);
}

bool engine::valid_id(const string &token) {
  if (token.empty() || token.size() > 8) {
    return false;
  }
  if (token[0] < 'A' || token[0] > 'Z') {
    return false;
  }
  for (size_t index = 1; index < token.size(); index += 1) {
    const char ch = token[index];
    const bool alpha = ch >= 'A' && ch <= 'Z';
    const bool digit = ch >= '0' && ch <= '9';
    if (!alpha && !digit && ch != '_') {
      return false;
    }
  }
  return true;
}

string engine::require_id(const string &token) {
  if (!valid_id(token)) {
    throw LexError(Status::BadArg);
  }
  return token;
}

const char *engine::status_code(Status status) {
  switch (status) {
    case Status::Ok:
      return "OK";
    case Status::Syntax:
      return "SYNTAX";
    case Status::BadArg:
      return "ARG";
    case Status::Range:
      return "RANGE";
    case Status::Dup:
      return "DUP";
    case Status::NotFound:
      return "NO_DRIVER";
    case Status::NoSession:
      return "NO_SESSION";
    case Status::Limit:
      return "LIMIT";
    case Status::Empty:
      return "NOTHING";
    case Status::Overflow:
      return "OVERFLOW";
  }
  return "SYNTAX";
}
