#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool identChar(char ch) {
  return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
         (ch >= '0' && ch <= '9') || ch == '_';
}
}  // namespace

bool FieldMap::has(const string& key) const {
  return values.find(key) != values.end();
}

const string* FieldMap::find(const string& key) const {
  auto it = values.find(key);
  return it == values.end() ? nullptr : &it->second;
}

namespace engine {
namespace lexer {
vector<string> tokenize(const string& line) {
  vector<string> tokens;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
      ++index;
    }
    size_t start = index;
    while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
      ++index;
    }
    if (index > start) tokens.push_back(line.substr(start, index - start));
  }
  return tokens;
}

string upper(string value) {
  for (char& ch : value) {
    if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
  }
  return value;
}

bool isIdent(const string& value) {
  if (value.empty() || value.size() > 12) return false;
  for (char ch : value) {
    if (!identChar(ch)) return false;
  }
  return true;
}

i64 parseInteger(const FieldMap& fields, const string& key, i64 low, i64 high) {
  const string* raw = fields.find(key);
  if (raw == nullptr || raw->empty()) throw LexError("missing integer");
  size_t index = 0;
  bool negative = false;
  if ((*raw)[0] == '+' || (*raw)[0] == '-') {
    negative = (*raw)[0] == '-';
    index = 1;
  }
  if (index == raw->size()) throw LexError("not an integer");
  i64 number = 0;
  for (; index < raw->size(); ++index) {
    char ch = (*raw)[index];
    if (ch < '0' || ch > '9') throw LexError("not an integer");
    number = number * 10 + static_cast<i64>(ch - '0');
    if (number > 1000000000000LL) throw LexError("integer overflow");
  }
  if (negative) number = -number;
  if (number < low || number > high) throw LexError("integer out of range");
  return number;
}

FieldMap parseFields(const vector<string>& tokens, size_t start) {
  FieldMap fields;
  for (size_t index = start; index < tokens.size(); ++index) {
    const string& token = tokens[index];
    size_t split = token.find('=');
    if (split == string::npos || split == 0 || split + 1 == token.size()) {
      throw LexError("expected key=value");
    }
    string key = token.substr(0, split);
    for (char& ch : key) {
      if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    }
    if (fields.has(key)) throw LexError("duplicate field");
    fields.values[key] = token.substr(split + 1);
  }
  return fields;
}

void requireKeys(const FieldMap& fields, initializer_list<const char*> required,
                 initializer_list<const char*> optional) {
  for (const auto& item : fields.values) {
    bool allowed = false;
    for (const char* key : required) allowed = allowed || item.first == key;
    for (const char* key : optional) allowed = allowed || item.first == key;
    if (!allowed) throw LexError("unknown field");
  }
  for (const char* key : required) {
    if (!fields.has(key)) throw LexError("missing field");
  }
}
}  // namespace lexer
}  // namespace engine
