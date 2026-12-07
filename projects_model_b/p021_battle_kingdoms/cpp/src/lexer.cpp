#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

const char *const engine::KINDS[4] = {"FARM", "MINE", "BARRACKS", "WALL"};
const char *const engine::UNITS[3] = {"SPEAR", "ARCHER", "KNIGHT"};
const char *const engine::TERRAINS[4] = {"PLAIN", "FOREST", "HILL", "FORTRESS"};

bool engine::is_letter(char ch) {
  return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool engine::is_digit(char ch) {
  return ch >= '0' && ch <= '9';
}

bool engine::is_name(const string &token) {
  if (token.empty() || token.size() > MAX_NAME_LEN || !is_letter(token[0])) {
    return false;
  }
  for (char ch : token) {
    if (!(is_letter(ch) || is_digit(ch) || ch == '_')) {
      return false;
    }
  }
  return true;
}

vector<string> engine::tokenize(const string &line) {
  istringstream reader(line);
  vector<string> tokens;
  string token;
  while (reader >> token) {
    tokens.push_back(token);
  }
  return tokens;
}

void engine::require_args(const vector<string> &tokens, size_t expected) {
  if (tokens.size() != expected) {
    throw ArgError("ARG_COUNT");
  }
}

string engine::parse_name(const string &token) {
  if (!is_name(token)) {
    throw ArgError("NAME");
  }
  string lowered = token;
  for (char &ch : lowered) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return lowered;
}

i64 engine::parse_int(const string &token, i64 low, i64 high) {
  if (token.empty()) {
    throw ArgError("INT");
  }
  i64 value = 0;
  for (char ch : token) {
    if (!is_digit(ch)) {
      throw ArgError("INT");
    }
    value = value * 10 + (ch - '0');
    if (value > high) {
      throw ArgError("RANGE");
    }
  }
  if (value < low) {
    throw ArgError("RANGE");
  }
  return value;
}

string engine::parse_choice(const string &token, const char *const *allowed, int count,
                            const string &code) {
  string upper = token;
  for (char &ch : upper) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  for (int i = 0; i < count; ++i) {
    if (upper == allowed[i]) {
      return upper;
    }
  }
  throw ArgError(code);
}
