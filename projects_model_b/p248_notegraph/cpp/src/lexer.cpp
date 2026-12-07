#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::status_text(Status status) {
  switch (status) {
    case Status::Ok: return "OK";
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "BAD_ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Exists: return "EXISTS";
    case Status::Empty: return "EMPTY";
    case Status::UnknownCmd: return "UNKNOWN_CMD";
  }
  return "INTERNAL";
}

static string trim_text(const string &line) {
  size_t first = 0;
  size_t last = line.size();
  while (first < last && isspace(static_cast<unsigned char>(line[first]))) {
    first += 1;
  }
  while (last > first && isspace(static_cast<unsigned char>(line[last - 1]))) {
    last -= 1;
  }
  return line.substr(first, last - first);
}

static string lower_text(string value) {
  for (char &ch : value) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return value;
}

optional<Lexed> engine::parse_line(const string &line) {
  string text = trim_text(line);
  if (text.empty()) {
    return nullopt;
  }
  istringstream stream(text);
  vector<string> parts;
  string token;
  while (stream >> token) {
    parts.push_back(token);
    if (parts.size() > 16) {
      throw CliError(Status::Syntax);
    }
  }
  string command = parts[0];
  for (char &ch : command) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  for (char ch : command) {
    if (ch < 'A' || ch > 'Z') {
      throw CliError(Status::Syntax);
    }
  }
  Lexed result;
  result.command = command;
  for (size_t index = 1; index < parts.size(); ++index) {
    const string &item = parts[index];
    size_t equals = item.find('=');
    if (equals == string::npos || item.find('=', equals + 1) != string::npos) {
      throw CliError(Status::Syntax);
    }
    string key = lower_text(item.substr(0, equals));
    string value = item.substr(equals + 1);
    if (key.empty() || value.empty()) {
      throw CliError(Status::Syntax);
    }
    for (char ch : key) {
      if ((ch < 'a' || ch > 'z') && ch != '_') {
        throw CliError(Status::Syntax);
      }
    }
    if (result.args.count(key) != 0) {
      throw CliError(Status::Syntax);
    }
    result.args[key] = value;
  }
  return result;
}

void engine::require_args(const Args &args, const vector<string> &allowed,
                          const vector<string> &required) {
  for (const auto &entry : args) {
    if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      throw CliError(Status::Syntax);
    }
  }
  for (const string &key : required) {
    if (args.count(key) == 0) {
      throw CliError(Status::Syntax);
    }
  }
}

int engine::read_int(const Args &args, const string &key, optional<int> fallback,
                     int low, int high) {
  auto found = args.find(key);
  if (found == args.end()) {
    if (!fallback.has_value()) {
      throw CliError(Status::Syntax);
    }
    return fallback.value();
  }
  const string &text = found->second;
  size_t start = 0;
  if (text[0] == '+' || text[0] == '-') {
    start = 1;
  }
  if (start == text.size()) {
    throw CliError(Status::BadArg);
  }
  i64 value = 0;
  for (size_t index = start; index < text.size(); ++index) {
    char ch = text[index];
    if (ch < '0' || ch > '9') {
      throw CliError(Status::BadArg);
    }
    value = value * 10 + (ch - '0');
    if (value > 1000000000LL) {
      throw CliError(Status::BadArg);
    }
  }
  if (text[0] == '-') {
    value = -value;
  }
  if (value < low || value > high) {
    throw CliError(Status::BadArg);
  }
  return static_cast<int>(value);
}

string engine::read_enum(const Args &args, const string &key,
                         const vector<string> &choices,
                         optional<string> fallback) {
  auto found = args.find(key);
  if (found == args.end()) {
    if (!fallback.has_value()) {
      throw CliError(Status::Syntax);
    }
    return fallback.value();
  }
  string value = lower_text(found->second);
  if (find(choices.begin(), choices.end(), value) == choices.end()) {
    throw CliError(Status::BadArg);
  }
  return value;
}

bool engine::is_identifier(const string &value, size_t limit) {
  if (value.empty() || value.size() > limit) {
    return false;
  }
  for (char ch : value) {
    bool safe = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
    if (!safe) {
      return false;
    }
  }
  return true;
}

bool engine::is_label(const string &value) {
  if (value.empty() || value.size() > 48) {
    return false;
  }
  for (char ch : value) {
    bool safe = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '.' ||
                ch == ':' || ch == '-';
    if (!safe) {
      return false;
    }
  }
  return true;
}

string engine::read_id(const Args &args, const string &key, bool required) {
  auto found = args.find(key);
  if (found == args.end()) {
    if (required) {
      throw CliError(Status::Syntax);
    }
    return "";
  }
  if (!is_identifier(found->second)) {
    throw CliError(Status::BadArg);
  }
  return found->second;
}

string engine::read_label(const Args &args, const string &key, bool required) {
  auto found = args.find(key);
  if (found == args.end()) {
    if (required) {
      throw CliError(Status::Syntax);
    }
    return "";
  }
  if (!is_label(found->second)) {
    throw CliError(Status::BadArg);
  }
  return found->second;
}
