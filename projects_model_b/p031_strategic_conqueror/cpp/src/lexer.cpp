#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
string lower_copy(const string &text) {
  string out = text;
  for (char &ch : out) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  return out;
}

string upper_copy(const string &text) {
  string out = text;
  for (char &ch : out) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  return out;
}

bool parse_i64(const string &text, i64 &value) {
  if (text.empty()) return false;
  size_t pos = 0;
  bool negative = false;
  if (text[0] == '+' || text[0] == '-') {
    negative = text[0] == '-';
    pos = 1;
  }
  if (pos == text.size()) return false;
  i64 acc = 0;
  for (; pos < text.size(); ++pos) {
    char ch = text[pos];
    if (ch < '0' || ch > '9') return false;
    int digit = ch - '0';
    if (acc > (numeric_limits<i64>::max() - digit) / 10) return false;
    acc = acc * 10 + digit;
  }
  value = negative ? -acc : acc;
  return true;
}

bool allowed_key(const string &key, const vector<string> &required,
                 const vector<string> &optional) {
  return find(required.begin(), required.end(), key) != required.end() ||
         find(optional.begin(), optional.end(), key) != optional.end();
}
}  // namespace

Status engine::decode_line(const string &line, string &command, FieldMap &fields) {
  istringstream stream(line);
  string head;
  if (!(stream >> head)) return Status::Ok;
  command = upper_copy(head);
  vector<string> required;
  vector<string> optional;
  if (command == "INIT") {
    required = {"regions", "gold", "troops"};
    optional = {"capacity"};
  } else if (command == "MARCH") {
    required = {"region", "troops"};
  } else if (command == "RECRUIT") {
    required = {"troops"};
  } else if (command == "ROLLBACK") {
    required = {"steps"};
  } else if (command == "FILTER") {
    optional = {"terrain", "owner", "min_value", "max_defense", "sort", "order", "top"};
  } else if (command == "REPORT") {
  } else {
    return Status::Cmd;
  }
  fields.values.clear();
  string token;
  while (stream >> token) {
    size_t eq = token.find('=');
    if (eq == string::npos || eq == 0 || eq + 1 == token.size() ||
        token.find('=', eq + 1) != string::npos) {
      return Status::Syntax;
    }
    string key = lower_copy(token.substr(0, eq));
    string value = token.substr(eq + 1);
    if (!allowed_key(key, required, optional)) return Status::Key;
    if (fields.values.count(key) != 0) return Status::Duplicate;
    fields.values[key] = value;
  }
  for (const string &key : required) {
    if (fields.values.count(key) == 0) return Status::Missing;
  }
  return Status::Ok;
}

Status engine::int_field(const FieldMap &fields, const string &key, i64 fallback,
                         i64 low, i64 high, i64 &value) {
  auto found = fields.values.find(key);
  if (found == fields.values.end()) {
    value = fallback;
    return Status::Ok;
  }
  i64 parsed = 0;
  if (!parse_i64(found->second, parsed)) return Status::Type;
  if (parsed < low || parsed > high) return Status::Range;
  value = parsed;
  return Status::Ok;
}

Status engine::enum_field(const FieldMap &fields, const string &key,
                          const string &fallback,
                          const vector<string> &allowed, string &value) {
  auto found = fields.values.find(key);
  value = lower_copy(found == fields.values.end() ? fallback : found->second);
  if (find(allowed.begin(), allowed.end(), value) == allowed.end()) return Status::Value;
  return Status::Ok;
}
