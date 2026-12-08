#include "common.hpp"

#include <cctype>

using namespace std;

namespace engine {

namespace {

string trim_copy(const string& text) {
  size_t begin = 0;
  while (begin < text.size() && isspace(static_cast<unsigned char>(text[begin]))) {
    ++begin;
  }
  size_t end = text.size();
  while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
    --end;
  }
  return text.substr(begin, end - begin);
}

vector<string> split_ws(const string& text) {
  vector<string> parts;
  string current;
  for (char ch : text) {
    if (isspace(static_cast<unsigned char>(ch))) {
      if (!current.empty()) {
        parts.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    parts.push_back(current);
  }
  return parts;
}

}  // namespace

void tokenize(const string& line, string& command, vector<Token>& pairs) {
  pairs.clear();
  command.clear();
  const vector<string> parts = split_ws(trim_copy(line));
  if (parts.empty()) {
    return;
  }
  command = parts[0];
  for (char& ch : command) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  for (size_t index = 1; index < parts.size(); ++index) {
    const string& token = parts[index];
    const size_t sep = token.find('=');
    if (sep == string::npos || token.find('=', sep + 1) != string::npos) {
      throw RequestError(Status::BadArg, "SYNTAX");
    }
    const string key = token.substr(0, sep);
    const string value = token.substr(sep + 1);
    if (key.empty() || value.empty()) {
      throw RequestError(Status::BadArg, "SYNTAX");
    }
    pairs.emplace_back(key, value);
  }
}

Args decode_args(const vector<Token>& pairs, const set<string>& allowed) {
  Args args;
  for (const Token& token : pairs) {
    if (allowed.count(token.first) == 0) {
      throw RequestError(Status::BadArg, "SYNTAX");
    }
    if (args.count(token.first) != 0) {
      throw RequestError(Status::BadArg, "SYNTAX");
    }
    args[token.first] = token.second;
  }
  return args;
}

i64 decode_int(const string& text, i64 low, i64 high) {
  if (text.empty()) {
    throw RequestError(Status::BadArg, "ARG");
  }
  i64 value = 0;
  for (char ch : text) {
    if (ch < '0' || ch > '9') {
      throw RequestError(Status::BadArg, "ARG");
    }
    value = value * 10 + (ch - '0');
    if (value > high) {
      throw RequestError(Status::BadArg, "ARG");
    }
  }
  if (value < low) {
    throw RequestError(Status::BadArg, "ARG");
  }
  return value;
}

string decode_id(const string& text) {
  if (text.size() < 1 || text.size() > 12) {
    throw RequestError(Status::BadArg, "ARG");
  }
  for (size_t index = 0; index < text.size(); ++index) {
    const char ch = text[index];
    const bool alpha = ch >= 'a' && ch <= 'z';
    const bool digit = ch >= '0' && ch <= '9';
    if (index == 0 ? !alpha : !(alpha || digit || ch == '_')) {
      throw RequestError(Status::BadArg, "ARG");
    }
  }
  return text;
}

string decode_choice(const string& text, const set<string>& choices) {
  if (choices.count(text) == 0) {
    throw RequestError(Status::BadArg, "ARG");
  }
  return text;
}

void require_keys(const Args& args, initializer_list<const char*> keys) {
  for (const char* key : keys) {
    if (args.count(string(key)) == 0) {
      throw RequestError(Status::BadArg, "SYNTAX");
    }
  }
}

}  // namespace engine
