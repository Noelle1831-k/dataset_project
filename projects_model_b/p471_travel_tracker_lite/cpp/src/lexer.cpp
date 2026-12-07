#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> engine::COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
                                         "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
const vector<string> engine::FILTER_KEYS = {"mode", "min_days", "max_days", "min_score",
                                            "sort", "order", "limit"};
const vector<string> engine::SORT_KEYS = {"id", "days", "budget", "score"};
const vector<string> engine::ORDERS = {"asc", "desc"};

vector<string> engine::splitLine(const string &line) {
  vector<string> tokens;
  string current;
  for (char ch : line) {
    if (isspace(static_cast<unsigned char>(ch))) {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    tokens.push_back(current);
  }
  return tokens;
}

string engine::commandOf(const vector<string> &tokens) {
  if (tokens.empty() || find(COMMANDS.begin(), COMMANDS.end(), tokens[0]) == COMMANDS.end()) {
    throw Problem("CMD");
  }
  return tokens[0];
}

map<string, string> engine::parsePairs(const vector<string> &tokens,
                                       const vector<string> &allowed) {
  map<string, string> pairs;
  for (size_t index = 1; index < tokens.size(); ++index) {
    size_t eq = tokens[index].find('=');
    if (eq == string::npos) {
      throw Problem("SYNTAX");
    }
    string key = tokens[index].substr(0, eq);
    string value = tokens[index].substr(eq + 1);
    if (find(allowed.begin(), allowed.end(), key) == allowed.end() || value.empty() ||
        pairs.count(key) != 0) {
      throw Problem("ARG");
    }
    pairs[key] = value;
  }
  return pairs;
}

i64 engine::decodeInt(const string &text, i64 low, i64 high) {
  if (text.empty()) {
    throw Problem("TYPE");
  }
  size_t start = text[0] == '-' ? 1 : 0;
  if (start >= text.size()) {
    throw Problem("TYPE");
  }
  for (size_t index = start; index < text.size(); ++index) {
    if (!isdigit(static_cast<unsigned char>(text[index]))) {
      throw Problem("TYPE");
    }
  }
  i64 value = strtoll(text.c_str(), nullptr, 10);
  if (value < low || value > high) {
    throw Problem("RANGE");
  }
  return value;
}

string engine::decodeWord(const string &text, size_t low, size_t high) {
  if (text.size() < low || text.size() > high) {
    throw Problem("RANGE");
  }
  for (char ch : text) {
    unsigned char byte = static_cast<unsigned char>(ch);
    if (!isalnum(byte) && byte != '_' && byte != '-') {
      throw Problem("TYPE");
    }
  }
  return text;
}

string engine::decodeChoice(const string &text, const vector<string> &choices) {
  if (find(choices.begin(), choices.end(), text) == choices.end()) {
    throw Problem("ARG");
  }
  return text;
}

string engine::requireKey(const map<string, string> &pairs, const string &key) {
  auto it = pairs.find(key);
  if (it == pairs.end()) {
    throw Problem("ARG");
  }
  return it->second;
}
