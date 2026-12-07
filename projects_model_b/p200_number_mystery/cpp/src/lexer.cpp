#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool alpha_token(const string& token) {
  if (token.empty()) {
    return false;
  }
  for (char ch : token) {
    if (!std::isalpha(static_cast<unsigned char>(ch))) {
      return false;
    }
  }
  return true;
}

}  // namespace

string engine::status_code(Status status) {
  switch (status) {
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Syntax: return "SYNTAX";
    case Status::Bounds: return "BOUNDS";
    case Status::State: return "STATE";
    case Status::Full: return "FULL";
    case Status::Ok: return "OK";
  }
  return "ARG";
}

Status engine::lex_parse_line(const string& text, bool& blank, ParsedLine& out) {
  blank = false;
  if (text.size() > 1024) {
    return Status::Syntax;
  }
  istringstream stream(text);
  vector<string> parts;
  string token;
  while (stream >> token) {
    parts.push_back(token);
  }
  if (parts.empty()) {
    blank = true;
    return Status::Ok;
  }
  if (parts.size() > 9 || parts[0].find('=') != string::npos || !alpha_token(parts[0])) {
    return Status::Syntax;
  }
  ParsedLine parsed;
  parsed.command = parts[0];
  for (char& ch : parsed.command) {
    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
  }
  for (size_t i = 1; i < parts.size(); ++i) {
    const string& item = parts[i];
    const size_t equal = item.find('=');
    if (equal == string::npos) {
      return Status::Syntax;
    }
    const string key = item.substr(0, equal);
    const string value = item.substr(equal + 1);
    if (key.empty() || value.empty() || value.find('=') != string::npos || !alpha_token(key)) {
      return Status::Syntax;
    }
    string lower = key;
    for (char& ch : lower) {
      ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    if (parsed.params.count(lower) != 0) {
      return Status::Syntax;
    }
    parsed.params.emplace(lower, value);
  }
  out = std::move(parsed);
  return Status::Ok;
}

Status engine::lex_decode_int(const string& text, i64 low, i64 high, i64& out) {
  if (text.empty()) {
    return Status::Syntax;
  }
  size_t start = 0;
  if (text[0] == '+' || text[0] == '-') {
    start = 1;
  }
  if (start == text.size()) {
    return Status::Syntax;
  }
  for (size_t i = start; i < text.size(); ++i) {
    if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
      return Status::Syntax;
    }
  }
  if (text.size() - start > 18) {
    return Status::Bounds;
  }
  i64 value = 0;
  try {
    value = std::stoll(text);
  } catch (...) {
    return Status::Bounds;
  }
  if (value < low || value > high) {
    return Status::Bounds;
  }
  out = value;
  return Status::Ok;
}

Status engine::lex_require_params(const ParsedLine& line,
                                  const vector<string>& allowed,
                                  const vector<string>& required) {
  for (const auto& item : line.params) {
    if (std::find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
      return Status::BadArg;
    }
  }
  for (const string& key : required) {
    if (line.params.count(key) == 0) {
      return Status::BadArg;
    }
  }
  return Status::Ok;
}

Status engine::lex_text_param(const ParsedLine& line, const string& key,
                              const vector<string>& choices, const string& fallback,
                              string& out) {
  string raw;
  const auto found = line.params.find(key);
  if (found == line.params.end()) {
    if (fallback.empty()) {
      return Status::BadArg;
    }
    raw = fallback;
  } else {
    raw = found->second;
  }
  for (char& ch : raw) {
    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
  }
  if (std::find(choices.begin(), choices.end(), raw) == choices.end()) {
    return Status::BadArg;
  }
  out = raw;
  return Status::Ok;
}

Status engine::lex_optional_int(const ParsedLine& line, const string& key,
                                i64 low, i64 high, i64 fallback, i64& out) {
  const auto found = line.params.find(key);
  if (found == line.params.end()) {
    out = fallback;
    return Status::Ok;
  }
  return lex_decode_int(found->second, low, high, out);
}
