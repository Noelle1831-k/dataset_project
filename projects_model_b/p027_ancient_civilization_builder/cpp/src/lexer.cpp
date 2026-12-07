#include "common.hpp"

namespace engine {
using namespace std;

vector<string> lexTokenize(const string &line) {
  vector<string> tokens;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) {
      ++i;
    }
    size_t start = i;
    while (i < line.size() && !isspace(static_cast<unsigned char>(line[i]))) {
      ++i;
    }
    if (start < i) {
      tokens.push_back(line.substr(start, i - start));
    }
  }
  return tokens;
}

i64 lexParseInt(const string &text, i64 lo, i64 hi) {
  if (text.empty() || text.size() > 12) {
    throw CommandError("TYPE");
  }
  for (char ch : text) {
    if (ch < '0' || ch > '9') {
      throw CommandError("TYPE");
    }
  }
  i64 value = stoll(text);
  if (value < lo || value > hi) {
    throw CommandError("RANGE");
  }
  return value;
}

string lexParseIdent(const string &text) {
  if (text.empty() || text.size() > 16 || text[0] < 'a' || text[0] > 'z') {
    throw CommandError("ARG");
  }
  for (char ch : text) {
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !digit && ch != '_') {
      throw CommandError("ARG");
    }
  }
  return text;
}

map<string, string> lexSplitFields(const vector<string> &tokens) {
  map<string, string> fields;
  for (const string &token : tokens) {
    size_t eq = token.find('=');
    if (eq == string::npos || eq == 0 || eq + 1 >= token.size()) {
      throw CommandError("SYNTAX");
    }
    string key = token.substr(0, eq);
    string value = token.substr(eq + 1);
    if (fields.count(key) > 0) {
      throw CommandError("SYNTAX");
    }
    fields[key] = value;
  }
  return fields;
}

ParsedLine lexParseLine(const string &line, const vector<string> &allowed,
                        const vector<string> &required) {
  vector<string> tokens = lexTokenize(line);
  if (tokens.empty()) {
    throw CommandError("SYNTAX");
  }
  const string &verb = tokens[0];
  if (verb.find('=') != string::npos || verb.size() > 8) {
    throw CommandError("SYNTAX");
  }
  for (char ch : verb) {
    bool lower = ch >= 'a' && ch <= 'z';
    bool upper = ch >= 'A' && ch <= 'Z';
    if (!lower && !upper) {
      throw CommandError("SYNTAX");
    }
  }
  vector<string> tail(tokens.begin() + 1, tokens.end());
  ParsedLine parsed;
  parsed.verb = verb;
  for (char &ch : parsed.verb) {
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 32);
    }
  }
  parsed.fields = lexSplitFields(tail);
  for (const auto &entry : parsed.fields) {
    if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      throw CommandError("SYNTAX");
    }
  }
  for (const string &key : required) {
    if (parsed.fields.count(key) == 0) {
      throw CommandError("ARG");
    }
  }
  return parsed;
}

void lexRequireChoice(const string &value, const vector<string> &choices) {
  if (find(choices.begin(), choices.end(), value) == choices.end()) {
    throw CommandError("ARG");
  }
}

}  // namespace engine
