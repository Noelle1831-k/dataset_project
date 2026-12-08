#include "common.hpp"

using namespace std;

namespace engine {

string lex_upper(const string& text) {
  string out = text;
  for (char& ch : out) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  return out;
}

string lex_lower(const string& text) {
  string out = text;
  for (char& ch : out) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return out;
}

Status lex_split(const string& line, string& command, vector<Field>& fields) {
  command.clear();
  fields.clear();
  size_t begin = 0;
  size_t stop = line.size();
  while (begin < stop && isspace(static_cast<unsigned char>(line[begin])) != 0) {
    ++begin;
  }
  while (stop > begin && isspace(static_cast<unsigned char>(line[stop - 1])) != 0) {
    --stop;
  }
  if (begin >= stop) {
    return Status::Ok;
  }
  vector<string> parts;
  size_t cursor = begin;
  while (cursor < stop) {
    size_t edge = cursor;
    while (edge < stop && isspace(static_cast<unsigned char>(line[edge])) == 0) {
      ++edge;
    }
    parts.push_back(line.substr(cursor, edge - cursor));
    cursor = edge;
    while (cursor < stop && isspace(static_cast<unsigned char>(line[cursor])) != 0) {
      ++cursor;
    }
  }
  command = lex_upper(parts[0]);
  vector<string> seen;
  for (size_t index = 1; index < parts.size(); ++index) {
    size_t equal_at = parts[index].find('=');
    if (equal_at == string::npos) {
      return Status::Syntax;
    }
    string key = parts[index].substr(0, equal_at);
    string value = parts[index].substr(equal_at + 1);
    if (key.empty() || value.empty()) {
      return Status::Syntax;
    }
    for (char ch : key) {
      if (isalnum(static_cast<unsigned char>(ch)) == 0 && ch != '_') {
        return Status::Syntax;
      }
    }
    key = lex_lower(key);
    if (find(seen.begin(), seen.end(), key) != seen.end()) {
      return Status::Syntax;
    }
    seen.push_back(key);
    fields.push_back(Field{key, value});
  }
  return Status::Ok;
}

Status lex_int(const string& text, i64 low, i64 high, i64& out) {
  if (text.empty() || text.size() > 12) {
    return Status::BadArg;
  }
  i64 value = 0;
  for (char ch : text) {
    if (ch < '0' || ch > '9') {
      return Status::BadArg;
    }
    value = value * 10 + static_cast<i64>(ch - '0');
  }
  if (value < low || value > high) {
    return Status::BadArg;
  }
  out = value;
  return Status::Ok;
}

Status lex_enum(const string& text, const vector<string>& allowed, string& out) {
  string token = lex_upper(text);
  if (find(allowed.begin(), allowed.end(), token) == allowed.end()) {
    return Status::BadArg;
  }
  out = token;
  return Status::Ok;
}

Status lex_id(const string& text, string& out) {
  if (text.size() < 1 || text.size() > 24) {
    return Status::BadArg;
  }
  for (char ch : text) {
    if (isalnum(static_cast<unsigned char>(ch)) == 0 && ch != '_' && ch != '-') {
      return Status::BadArg;
    }
  }
  out = text;
  return Status::Ok;
}

string lex_error(Status status) {
  switch (status) {
    case Status::Syntax:
      return "ERR SYNTAX";
    case Status::BadArg:
      return "ERR BAD_ARG";
    case Status::UnknownField:
      return "ERR UNKNOWN_FIELD";
    case Status::MissingField:
      return "ERR MISSING_FIELD";
    case Status::Duplicate:
      return "ERR DUPLICATE";
    case Status::NotFound:
      return "ERR NOT_FOUND";
    case Status::Conflict:
      return "ERR STATE_CONFLICT";
    case Status::Policy:
      return "ERR POLICY_DENIED";
    case Status::NoHistory:
      return "ERR INSUFFICIENT_HISTORY";
    case Status::UnknownCommand:
      return "ERR UNKNOWN_COMMAND";
    case Status::Ok:
      break;
  }
  return "ERR BAD_ARG";
}

}  // namespace engine
