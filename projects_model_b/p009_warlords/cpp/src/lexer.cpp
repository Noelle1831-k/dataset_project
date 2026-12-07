#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& line) {
  vector<string> tokens;
  istringstream stream(line);
  string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  return tokens;
}

bool engine::parseInteger(const string& token, i64& value) {
  if (token.empty()) {
    return false;
  }
  size_t index = 0;
  bool negative = false;
  if (token[index] == '+' || token[index] == '-') {
    negative = token[index] == '-';
    index += 1;
  }
  if (index == token.size()) {
    return false;
  }
  i64 result = 0;
  const i64 maximum = numeric_limits<i64>::max();
  for (; index < token.size(); index += 1) {
    const unsigned char ch = static_cast<unsigned char>(token[index]);
    if (!isdigit(ch)) {
      return false;
    }
    const i64 digit = static_cast<i64>(ch - '0');
    if (result > (maximum - digit) / 10) {
      return false;
    }
    result = result * 10 + digit;
  }
  value = negative ? -result : result;
  return true;
}

bool engine::inRange(i64 value, i64 low, i64 high) {
  return value >= low && value <= high;
}

bool engine::validName(const string& name) {
  if (name.empty() || name.size() > 12) {
    return false;
  }
  for (const char raw : name) {
    const unsigned char ch = static_cast<unsigned char>(raw);
    if (!(isalnum(ch) || ch == '_')) {
      return false;
    }
  }
  return true;
}

bool engine::parseTerrain(const string& token, Terrain& terrain) {
  for (int index = 0; index < 5; index += 1) {
    const Terrain candidate = terrainAt(index);
    if (token == terrainName(candidate)) {
      terrain = candidate;
      return true;
    }
  }
  return false;
}

const char* engine::statusName(Status status) {
  switch (status) {
    case Status::Ok: return "OK";
    case Status::BadArg: return "ARGS";
    case Status::BadRange: return "RANGE";
    case Status::BadName: return "NAME";
    case Status::BadTerrain: return "TERRAIN";
    case Status::Exists: return "EXISTS";
    case Status::Capacity: return "CAPACITY";
    case Status::NotFound: return "NOT_FOUND";
    case Status::State: return "STATE";
    case Status::Funds: return "FUNDS";
    case Status::Limit: return "LIMIT";
    case Status::Troops: return "TROOPS";
    case Status::Empty: return "EMPTY";
    case Status::Unknown: return "UNKNOWN";
  }
  return "UNKNOWN";
}
