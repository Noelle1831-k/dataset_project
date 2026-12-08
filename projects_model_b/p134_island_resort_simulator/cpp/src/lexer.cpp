#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static bool digitsOnly(const string &text, size_t start) {
  if (start >= text.size()) return false;
  for (size_t pos = start; pos < text.size(); ++pos) {
    if (!isdigit(static_cast<unsigned char>(text[pos]))) return false;
  }
  return true;
}

Parsed parseLine(const string &line) {
  Parsed parsed;
  stringstream stream(line);
  string token;
  if (!(stream >> parsed.cmd)) return parsed;
  for (char &ch : parsed.cmd) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  while (stream >> token) {
    size_t at = token.find('=');
    if (at == string::npos || at == 0 || at + 1 == token.size()) {
      parsed.ok = false; parsed.error = "SYNTAX"; return parsed;
    }
    string key = token.substr(0, at);
    if (parsed.args.count(key)) { parsed.ok = false; parsed.error = "SYNTAX"; return parsed; }
    parsed.args[key] = token.substr(at + 1);
  }
  return parsed;
}

bool parseInt(const string &text, i64 low, i64 high, i64 &out, string &error) {
  size_t start = (!text.empty() && text[0] == '-') ? 1 : 0;
  if (!digitsOnly(text, start)) { error = "RANGE"; return false; }
  i64 value = 0;
  for (size_t pos = start; pos < text.size(); ++pos) {
    int digit = text[pos] - '0';
    if (value > (LLONG_MAX - digit) / 10) { error = "RANGE"; return false; }
    value = value * 10 + digit;
  }
  if (start == 1) value = -value;
  if (value < low || value > high) { error = "RANGE"; return false; }
  out = value; return true;
}

bool parseId(const string &text, string &out, string &error) {
  if (text.empty() || text.size() > 16) { error = "ID"; return false; }
  for (char ch : text) {
    if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') { error = "ID"; return false; }
  }
  out = text; return true;
}

bool parseKind(const string &text, string &out, string &error) {
  if (text != "hotel" && text != "restaurant" && text != "sport" && text != "spa") {
    error = "KIND"; return false;
  }
  out = text; return true;
}

string requireKeys(const map<string, string> &args, initializer_list<const char *> keys) {
  for (const char *key : keys) if (!args.count(key)) return "MISSING";
  return "";
}

string onlyKeys(const map<string, string> &args, initializer_list<const char *> keys) {
  for (const auto &entry : args) {
    bool allowed = false;
    for (const char *key : keys) if (entry.first == key) allowed = true;
    if (!allowed) return "ARG";
  }
  return "";
}
}
