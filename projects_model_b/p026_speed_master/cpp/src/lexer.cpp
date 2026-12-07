#include "common.hpp"

using namespace std;
using namespace engine;

PairMap engine::decodeLine(const string &line, string &command) {
  istringstream stream(line);
  vector<string> tokens;
  string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  if (tokens.empty()) {
    throw ProtocolError{"BAD_SYNTAX"};
  }
  command = tokens[0];
  for (char &ch : command) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  PairMap pairs;
  for (size_t index = 1; index < tokens.size(); ++index) {
    const string &tok = tokens[index];
    size_t split = tok.find('=');
    if (split == string::npos || split == 0 || split + 1 == tok.size()) {
      throw ProtocolError{"BAD_SYNTAX"};
    }
    string key = tok.substr(0, split);
    for (char &ch : key) {
      ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (pairs.count(key) > 0) {
      throw ProtocolError{"BAD_ARG"};
    }
    pairs[key] = tok.substr(split + 1);
  }
  return pairs;
}

i64 engine::parseNonNeg(const string &raw) {
  if (raw.empty()) {
    throw ProtocolError{"BAD_TYPE"};
  }
  for (char ch : raw) {
    if (ch < '0' || ch > '9') {
      throw ProtocolError{"BAD_TYPE"};
    }
  }
  if (raw.size() > 9) {
    throw ProtocolError{"RANGE"};
  }
  return strtoll(raw.c_str(), nullptr, 10);
}

void engine::requireKeys(const PairMap &pairs, const vector<string> &keys, vector<string> &out) {
  if (pairs.size() != keys.size()) {
    throw ProtocolError{"BAD_ARG"};
  }
  out.clear();
  for (const string &key : keys) {
    PairMap::const_iterator slot = pairs.find(key);
    if (slot == pairs.end()) {
      throw ProtocolError{"BAD_ARG"};
    }
    out.push_back(slot->second);
  }
}

i64 engine::bounded(i64 value, i64 low, i64 high) {
  if (value < low || value > high) {
    throw ProtocolError{"RANGE"};
  }
  return value;
}

string engine::parseIdentifier(const string &raw) {
  if (!validIdentifier(raw)) {
    throw ProtocolError{"BAD_ARG"};
  }
  return raw;
}
