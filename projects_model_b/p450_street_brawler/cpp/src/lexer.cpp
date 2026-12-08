#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool validKey(const string &key) {
  if (key.empty() || !islower(static_cast<unsigned char>(key[0]))) return false;
  for (char ch : key) {
    if (!islower(static_cast<unsigned char>(ch)) &&
        !isdigit(static_cast<unsigned char>(ch)) && ch != '_') {
      return false;
    }
  }
  return true;
}
}

Status engine::lexParseLine(const string &raw, ParsedLine &parsed, bool &blank) {
  blank = false;
  size_t first = raw.find_first_not_of(" \t\r\n");
  if (first == string::npos || raw[first] == '#') { blank = true; return Status::Ok; }
  istringstream input(raw);
  vector<string> parts;
  string item;
  while (input >> item) parts.push_back(item);
  if (parts.empty()) { blank = true; return Status::Ok; }
  parsed = ParsedLine{};
  parsed.command = parts[0];
  for (char &ch : parsed.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  for (char ch : parsed.command) if (!isalpha(static_cast<unsigned char>(ch))) return Status::BadArg;
  for (size_t index = 1; index < parts.size(); ++index) {
    string token = parts[index];
    size_t split = token.find('=');
    if (split == string::npos || token.find('=', split + 1) != string::npos) return Status::BadArg;
    string key = token.substr(0, split);
    string value = token.substr(split + 1);
    if (!validKey(key) || value.empty() || parsed.args.count(key)) return Status::BadArg;
    parsed.args[key] = value;
  }
  return Status::Ok;
}

Status engine::lexRequireKeys(const map<string, string> &args,
                              const vector<string> &allowed,
                              const vector<string> &required) {
  for (const auto &entry : args) {
    if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) return Status::BadArg;
  }
  for (const string &key : required) if (!args.count(key)) return Status::BadArg;
  return Status::Ok;
}

Status engine::lexReadInt(const map<string, string> &args, const string &key,
                          i64 low, i64 high, bool required, i64 fallback, i64 &out) {
  if (!args.count(key)) {
    if (required) return Status::BadArg;
    out = fallback;
    return Status::Ok;
  }
  const string &raw = args.at(key);
  if (raw.empty()) return Status::BadArg;
  size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
  if (start == raw.size()) return Status::BadArg;
  for (size_t index = start; index < raw.size(); ++index) {
    if (!isdigit(static_cast<unsigned char>(raw[index]))) return Status::BadArg;
  }
  i64 value = 0;
  try { value = stoll(raw); } catch (...) { return Status::BadArg; }
  if (value < low || value > high) return Status::BadArg;
  out = value;
  return Status::Ok;
}

Status engine::lexReadText(const map<string, string> &args, const string &key,
                           bool required, const string &fallback, string &out) {
  if (!args.count(key)) {
    if (required) return Status::BadArg;
    out = fallback;
    return Status::Ok;
  }
  out = args.at(key);
  return Status::Ok;
}

Status engine::lexValidateId(const string &id) {
  if (id.empty() || id.size() > 12) return Status::BadArg;
  for (char ch : id) {
    if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') return Status::BadArg;
    if (isupper(static_cast<unsigned char>(ch))) return Status::BadArg;
  }
  return Status::Ok;
}

const char *engine::lexStatusName(Status status) {
  switch (status) {
    case Status::Ok: return "OK";
    case Status::BadArg: return "BAD_ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Exists: return "EXISTS";
    case Status::NotReady: return "NOT_READY";
    case Status::State: return "STATE";
    case Status::Meter: return "METER";
    case Status::Range: return "RANGE";
    default: return "UNKNOWN_CMD";
  }
}
