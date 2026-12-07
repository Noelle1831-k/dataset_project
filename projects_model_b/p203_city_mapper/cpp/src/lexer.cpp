#include "common.hpp"

using namespace std;

namespace engine {

string statusCode(Status status) {
  switch (status) {
    case Status::Ok: return "OK";
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::Duplicate: return "DUPLICATE";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::NoRoute: return "NO_ROUTE";
    case Status::Unknown: return "UNKNOWN_CMD";
  }
  return "ARG";
}

CliError::CliError(Status status)
    : exception(), status_(status), message_(statusCode(status)) {}

Status CliError::status() const { return status_; }
const char* CliError::what() const noexcept { return message_.c_str(); }

bool Params::has(const string& key) const {
  return values.find(key) != values.end();
}

string Params::get(const string& key, const string& fallback) const {
  auto found = values.find(key);
  return found == values.end() ? fallback : found->second;
}

bool isKey(const string& text) {
  if (text.empty() || text.size() > 14 || text[0] < 'a' || text[0] > 'z') return false;
  for (char ch : text) {
    bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
    if (!valid) return false;
  }
  return true;
}

bool isValue(const string& text) {
  if (text.empty() || text.size() > 24) return false;
  for (char ch : text) {
    bool valid = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '.'
                 || ch == ':' || ch == '-';
    if (!valid) return false;
  }
  return true;
}

LexResult parseLine(const string& line) {
  LexResult result;
  istringstream stream(line);
  string token;
  if (!(stream >> token)) return result;
  if (token.size() > 16) throw CliError(Status::Syntax);
  for (char ch : token) {
    if (ch < 'A' || ch > 'Z') throw CliError(Status::Syntax);
  }
  result.hasCommand = true;
  result.command = token;
  size_t fields = 0;
  while (stream >> token) {
    if (++fields > 12) throw CliError(Status::Syntax);
    size_t marker = token.find('=');
    if (marker == string::npos || marker == 0 || marker + 1 == token.size()) {
      throw CliError(Status::Syntax);
    }
    string key = token.substr(0, marker);
    string value = token.substr(marker + 1);
    if (!isKey(key) || !isValue(value) || result.params.has(key)) {
      throw CliError(Status::Syntax);
    }
    result.params.values[key] = value;
  }
  return result;
}

void ensureKeys(const Params& params, const vector<string>& allowed) {
  for (const auto& entry : params.values) {
    if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      throw CliError(Status::Syntax);
    }
  }
}

string requireText(const Params& params, const string& key) {
  if (!params.has(key)) throw CliError(Status::BadArg);
  return params.get(key);
}

i64 decodeInt(const Params& params, const string& key, bool required, i64 fallback) {
  if (!params.has(key)) {
    if (required) throw CliError(Status::BadArg);
    return fallback;
  }
  string raw = params.get(key);
  bool negative = !raw.empty() && raw[0] == '-';
  size_t start = negative ? 1 : 0;
  size_t length = raw.size() - start;
  if (length == 0 || length > 15) throw CliError(Status::BadArg);
  i64 value = 0;
  for (size_t index = start; index < raw.size(); ++index) {
    char ch = raw[index];
    if (ch < '0' || ch > '9') throw CliError(Status::BadArg);
    value = value * 10 + (ch - '0');
  }
  return negative ? -value : value;
}

}  // namespace engine
