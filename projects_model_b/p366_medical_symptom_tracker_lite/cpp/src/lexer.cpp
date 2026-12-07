#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool isWord(const string& text) {
  if (text.empty()) {
    return false;
  }
  for (char ch : text) {
    if (!isalpha(static_cast<unsigned char>(ch))) {
      return false;
    }
  }
  return true;
}

bool isNameChar(char ch) {
  unsigned char raw = static_cast<unsigned char>(ch);
  return isalnum(raw) || ch == '-' || ch == '_';
}

bool isKeyChar(char ch) {
  unsigned char raw = static_cast<unsigned char>(ch);
  return isalpha(raw) || ch == '_';
}

}  // namespace

string toLower(const string& text) {
  string lowered;
  lowered.reserve(text.size());
  for (char ch : text) {
    lowered.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
  }
  return lowered;
}

vector<string> tokenize(const string& line) {
  vector<string> tokens;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
      index += 1;
    }
    size_t start = index;
    while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
      index += 1;
    }
    if (index > start) {
      tokens.push_back(line.substr(start, index - start));
    }
  }
  return tokens;
}

Fields splitFields(const vector<string>& tokens) {
  Fields fields;
  for (const string& token : tokens) {
    size_t at = token.find('=');
    if (at == string::npos) {
      throw ProtocolError("SYNTAX");
    }
    string key = token.substr(0, at);
    string value = token.substr(at + 1);
    if (key.empty() || value.empty()) {
      throw ProtocolError("SYNTAX");
    }
    for (char ch : key) {
      if (!isKeyChar(ch)) {
        throw ProtocolError("SYNTAX");
      }
    }
    if (fields.count(key) > 0) {
      throw ProtocolError("SYNTAX");
    }
    fields.emplace(key, value);
  }
  return fields;
}

string decodeName(const string& text) {
  if (text.empty() || text.size() > 32) {
    throw ProtocolError("BAD_ARG");
  }
  string lowered = toLower(text);
  for (char ch : lowered) {
    if (!isNameChar(ch)) {
      throw ProtocolError("BAD_ARG");
    }
  }
  return lowered;
}

string decodeId(const string& text) {
  if (text.empty() || text.size() > 32) {
    throw ProtocolError("BAD_ARG");
  }
  for (char ch : text) {
    if (!isNameChar(ch)) {
      throw ProtocolError("BAD_ARG");
    }
  }
  return text;
}

i64 decodeInt(const string& text, i64 low, i64 high) {
  if (text.empty()) {
    throw ProtocolError("BAD_ARG");
  }
  i64 value = 0;
  for (char ch : text) {
    if (!isdigit(static_cast<unsigned char>(ch))) {
      throw ProtocolError("BAD_ARG");
    }
    i64 digit = ch - '0';
    if (value > (high - digit) / 10) {
      throw ProtocolError("BAD_ARG");
    }
    value = value * 10 + digit;
  }
  if (value < low) {
    throw ProtocolError("BAD_ARG");
  }
  return value;
}

void requireKeys(const Fields& fields, const vector<string>& required,
                 const vector<string>& optional) {
  for (const string& key : required) {
    if (fields.count(key) == 0) {
      throw ProtocolError("SYNTAX");
    }
  }
  for (const auto& pair : fields) {
    bool known = false;
    for (const string& key : required) {
      if (key == pair.first) {
        known = true;
      }
    }
    for (const string& key : optional) {
      if (key == pair.first) {
        known = true;
      }
    }
    if (!known) {
      throw ProtocolError("SYNTAX");
    }
  }
}

Parsed parseLine(const string& line) {
  vector<string> tokens = tokenize(line);
  if (tokens.empty() || !isWord(tokens[0])) {
    throw ProtocolError("SYNTAX");
  }
  Parsed parsed;
  parsed.command = toLower(tokens[0]);
  for (char& ch : parsed.command) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  vector<string> tail(tokens.begin() + 1, tokens.end());
  parsed.fields = splitFields(tail);
  return parsed;
}

}  // namespace engine
