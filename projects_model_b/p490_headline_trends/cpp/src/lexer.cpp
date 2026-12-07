#include "common.hpp"

using namespace std;
using namespace engine;

void engine::lexTokenize(const string &line, string &verb, RawList &raw) {
  raw.clear();
  verb.clear();
  size_t index = 0;
  const size_t len = line.size();
  while (index < len) {
    while (index < len && (line[index] == ' ' || line[index] == '\t')) index += 1;
    if (index >= len) break;
    size_t start = index;
    while (index < len && line[index] != ' ' && line[index] != '\t') index += 1;
    string token = line.substr(start, index - start);
    if (verb.empty()) {
      verb = token;
      for (char &ch : verb) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
      continue;
    }
    RawField field;
    size_t eq = token.find('=');
    if (eq == string::npos) {
      field.key = token;
      field.hasValue = false;
    } else {
      field.key = token.substr(0, eq);
      field.value = token.substr(eq + 1);
      field.hasValue = true;
    }
    for (char &ch : field.key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    raw.push_back(field);
  }
}

Status engine::lexCollect(const RawList &raw, FieldMap &out) {
  out.clear();
  for (const RawField &field : raw) {
    if (field.key.empty() || !field.hasValue) return Status::Syntax;
    if (out.count(field.key) > 0) return Status::Syntax;
    out[field.key] = field.value;
  }
  return Status::Ok;
}

Status engine::lexInt(const string &raw, i64 &value) {
  if (raw.empty()) return Status::BadArg;
  size_t pos = 0;
  bool negative = false;
  if (raw[0] == '+' || raw[0] == '-') {
    negative = raw[0] == '-';
    pos = 1;
  }
  if (pos >= raw.size()) return Status::BadArg;
  i64 acc = 0;
  for (; pos < raw.size(); pos += 1) {
    char ch = raw[pos];
    if (ch < '0' || ch > '9') return Status::BadArg;
    i64 digit = ch - '0';
    if (acc > (1000000000000000000LL - digit) / 10) return Status::BadArg;
    acc = acc * 10 + digit;
  }
  value = negative ? -acc : acc;
  return Status::Ok;
}

Status engine::lexBounded(const string &raw, i64 low, i64 high, i64 &value) {
  i64 parsed = 0;
  Status status = lexInt(raw, parsed);
  if (status != Status::Ok) return status;
  if (parsed < low || parsed > high) return Status::BadArg;
  value = parsed;
  return Status::Ok;
}

Status engine::lexCategory(const string &raw, string &out) {
  string lower = raw;
  for (char &ch : lower) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  for (const string &cat : categoryList()) {
    if (cat == lower) {
      out = cat;
      return Status::Ok;
    }
  }
  return Status::BadArg;
}

Status engine::lexChoice(const string &raw, const vector<string> &allowed, string &out) {
  string lower = raw;
  for (char &ch : lower) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  for (const string &item : allowed) {
    if (item == lower) {
      out = item;
      return Status::Ok;
    }
  }
  return Status::BadArg;
}

Status engine::lexRequire(const FieldMap &fields, const vector<string> &keys) {
  for (const string &key : keys) {
    if (fields.count(key) == 0) return Status::Syntax;
  }
  return Status::Ok;
}
