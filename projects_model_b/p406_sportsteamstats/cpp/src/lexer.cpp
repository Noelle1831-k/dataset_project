#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool isIdChar(char ch) {
  return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
         (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool isNameChar(char ch) {
  return isIdChar(ch) || ch == '.';
}

bool isSpaceChar(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

string trimText(const string& text) {
  size_t start = 0;
  size_t end = text.size();
  while (start < end && isSpaceChar(text[start])) start += 1;
  while (end > start && isSpaceChar(text[end - 1])) end -= 1;
  return text.substr(start, end - start);
}

}  // namespace

string engine::statusName(Status status) {
  switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadType: return "BAD_TYPE";
    case Status::Arg: return "ARG";
    case Status::Range: return "RANGE";
    case Status::Duplicate: return "DUP";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Conflict: return "CONFLICT";
    case Status::Empty: return "EMPTY";
    case Status::Unknown: return "UNKNOWN_CMD";
    default: return "OK";
  }
}

ParsedLine engine::splitCommand(const string& raw) {
  const string text = trimText(raw);
  if (text.empty()) return ParsedLine{true, "", {}};
  vector<string> parts;
  string token;
  for (char ch : text) {
    if (isSpaceChar(ch)) {
      if (!token.empty()) {
        parts.push_back(token);
        token.clear();
      }
    } else {
      token.push_back(ch);
    }
  }
  if (!token.empty()) parts.push_back(token);
  string command = parts.front();
  for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  vector<string> args(parts.begin() + 1, parts.end());
  return ParsedLine{false, command, args};
}

map<string, string> engine::parsePairs(const vector<string>& tokens) {
  map<string, string> pairs;
  for (const string& token : tokens) {
    const size_t mark = token.find('=');
    if (mark == string::npos) throw CommandError(Status::Syntax);
    string key = token.substr(0, mark);
    const string value = token.substr(mark + 1);
    if (key.empty() || value.empty()) throw CommandError(Status::Syntax);
    for (char& ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (!pairs.emplace(key, value).second) throw CommandError(Status::Syntax);
  }
  return pairs;
}

i64 engine::parseInteger(const string& text, i64 low, i64 high) {
  if (text.empty()) throw CommandError(Status::BadType);
  size_t index = 0;
  bool negative = false;
  if (text[0] == '-') {
    negative = true;
    index = 1;
  }
  if (index == text.size()) throw CommandError(Status::BadType);
  i64 value = 0;
  for (; index < text.size(); index += 1) {
    const char ch = text[index];
    if (ch < '0' || ch > '9') throw CommandError(Status::BadType);
    const i64 digit = ch - '0';
    if (value > (numeric_limits<i64>::max() - digit) / 10) {
      throw CommandError(Status::Range);
    }
    value = value * 10 + digit;
  }
  if (negative) value = -value;
  if (value < low || value > high) throw CommandError(Status::Range);
  return value;
}

void engine::validateKeys(const map<string, string>& pairs,
                          const vector<string>& required,
                          const vector<string>& optional) {
  set<string> allowed(required.begin(), required.end());
  allowed.insert(optional.begin(), optional.end());
  for (const string& key : required) {
    if (pairs.find(key) == pairs.end()) throw CommandError(Status::Arg);
  }
  for (const auto& entry : pairs) {
    if (allowed.find(entry.first) == allowed.end()) throw CommandError(Status::Arg);
  }
}

string engine::parseIdText(const string& value) {
  if (value.empty() || value.size() > 16) throw CommandError(Status::Arg);
  for (char ch : value) {
    if (!isIdChar(ch)) throw CommandError(Status::Arg);
  }
  return value;
}

string engine::parseNameText(const string& value) {
  if (value.empty() || value.size() > 24) throw CommandError(Status::Arg);
  for (char ch : value) {
    if (!isNameChar(ch)) throw CommandError(Status::Arg);
  }
  return value;
}
