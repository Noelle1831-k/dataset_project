#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine::lex {
static bool digits(const string &text) {
  if (text.empty()) return false;
  for (char ch : text) if (ch < '0' || ch > '9') return false;
  return true;
}

Tokens tokenize(const string &line) {
  Tokens result;
  istringstream stream(line);
  string word;
  while (stream >> word) result.words.push_back(word);
  return result;
}

i64 parseInt(const string &token, i64 low, i64 high) {
  if (!digits(token)) throw CliError("TYPE");
  i64 value = 0;
  for (char ch : token) {
    value = value * 10 + (ch - '0');
    if (value > high) throw CliError("RANGE");
  }
  if (value < low) throw CliError("RANGE");
  return value;
}

string parseIdent(const string &token) {
  if (token.empty() || token.size() > 16) throw CliError("ID");
  if (!isalnum(static_cast<unsigned char>(token[0]))) throw CliError("ID");
  for (char ch : token) {
    if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') throw CliError("ID");
  }
  return token;
}

Archetype parseArchetype(const string &token) {
  if (token == "RUSH") return Archetype::Rush;
  if (token == "CONTROL") return Archetype::Control;
  if (token == "ECON") return Archetype::Econ;
  if (token == "HYBRID") return Archetype::Hybrid;
  throw CliError("ARG");
}

Action parseAction(const string &token) {
  if (token == "CLAIM") return Action::Claim;
  if (token == "BUILD") return Action::Build;
  if (token == "STRIKE") return Action::Strike;
  if (token == "ADAPT") return Action::Adapt;
  throw CliError("ARG");
}

FilterSpec parseFilter(const vector<string> &args) {
  FilterSpec spec;
  map<string, bool> seen;
  for (const string &arg : args) {
    size_t eq = arg.find('=');
    if (eq == string::npos || eq == 0 || eq + 1 == arg.size() || arg.find('=', eq + 1) != string::npos) {
      throw CliError("SYNTAX");
    }
    string key = arg.substr(0, eq);
    string raw = arg.substr(eq + 1);
    if (seen[key]) throw CliError("SYNTAX");
    seen[key] = true;
    if (key == "archetype") {
      spec.hasArchetype = true;
      spec.archetype = parseArchetype(raw);
    } else if (key == "min_score") {
      spec.minScore = parseInt(raw, 0, 100000);
    } else if (key == "limit") {
      spec.limit = parseInt(raw, 1, 50);
    } else if (key == "sort") {
      if (raw != "score" && raw != "id") throw CliError("ARG");
      spec.sort = raw;
    } else {
      throw CliError("SYNTAX");
    }
  }
  return spec;
}
}
