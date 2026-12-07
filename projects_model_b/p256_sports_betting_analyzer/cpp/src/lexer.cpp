#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

static bool text_key(const string &key) {
  if (key.empty() || key[0] < 'a' || key[0] > 'z') return false;
  for (char ch : key) {
    bool okay = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
    if (!okay) return false;
  }
  return true;
}

static bool text_value(const string &value) {
  if (value.empty()) return false;
  for (char ch : value) {
    bool okay = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
    if (!okay) return false;
  }
  return true;
}

Parsed tokenize_line(const string &line) {
  Parsed parsed;
  string trimmed = line;
  const auto first = trimmed.find_first_not_of(" \t\r\n\v\f");
  if (first == string::npos) return parsed;
  const auto last = trimmed.find_last_not_of(" \t\r\n\v\f");
  trimmed = trimmed.substr(first, last - first + 1);
  istringstream stream(trimmed);
  string word;
  stream >> word;
  parsed.present = true;
  parsed.command = word;
  for (char &ch : parsed.command) ch = static_cast<char>(toupper(ch));
  while (stream >> word) {
    const auto split = word.find('=');
    if (split == string::npos) throw ProtocolError("SYNTAX");
    const string key = word.substr(0, split);
    const string value = word.substr(split + 1);
    if (!text_key(key) || value.empty()) throw ProtocolError("BAD_ARG");
    if (parsed.tokens.count(key) != 0) throw ProtocolError("DUPLICATE");
    if (value.size() > 16) throw ProtocolError("BOUNDS");
    parsed.tokens[key] = value;
  }
  return parsed;
}

i64 parse_int(const string &value, i64 low, i64 high) {
  if (value.empty()) throw ProtocolError("BAD_ARG");
  bool overflow = false;
  i64 number = 0;
  for (char ch : value) {
    if (ch < '0' || ch > '9') throw ProtocolError("BAD_ARG");
    if (!overflow) {
      number = number * 10 + (ch - '0');
      if (number > high) overflow = true;
    }
  }
  if (overflow || number < low) throw ProtocolError("BOUNDS");
  return number;
}

string parse_text(const string &value) {
  if (value.empty() || value.size() > 16) throw ProtocolError("BOUNDS");
  if (!text_value(value)) throw ProtocolError("BAD_ARG");
  return value;
}

string parse_choice(const string &value, const vector<string> &choices) {
  if (find(choices.begin(), choices.end(), value) == choices.end()) {
    throw ProtocolError("BAD_ARG");
  }
  return value;
}
}  // namespace engine
