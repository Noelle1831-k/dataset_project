#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool ascii_name(const string &text) {
  if (text.empty() || text.size() > 16) {
    return false;
  }
  for (char ch : text) {
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    if (!(letter || digit || ch == '_' || ch == '-')) {
      return false;
    }
  }
  return true;
}

string lower_text(string text) {
  for (char &ch : text) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return text;
}

string upper_text(string text) {
  for (char &ch : text) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  return text;
}

}  // namespace

string engine::lex_trim(const string &raw) {
  size_t first = 0;
  while (first < raw.size() && isspace(static_cast<unsigned char>(raw[first])) != 0) {
    first += 1;
  }
  size_t last = raw.size();
  while (last > first && isspace(static_cast<unsigned char>(raw[last - 1])) != 0) {
    last -= 1;
  }
  return raw.substr(first, last - first);
}

bool engine::lex_has(const ParseLine &line, const string &key) {
  for (const TokenPair &pair : line.pairs) {
    if (pair.key == key) {
      return true;
    }
  }
  return false;
}

string engine::lex_value(const ParseLine &line, const string &key) {
  for (const TokenPair &pair : line.pairs) {
    if (pair.key == key) {
      return pair.value;
    }
  }
  fail(Status::BadArg, "missing=" + key);
}

ParseLine engine::lex_parse(const string &line) {
  istringstream stream(line);
  ParseLine result;
  string token;
  if (!(stream >> result.cmd)) {
    fail(Status::Syntax, "cmd=");
  }
  result.cmd = upper_text(result.cmd);
  while (stream >> token) {
    size_t sep = token.find('=');
    if (sep == string::npos || token.find('=', sep + 1) != string::npos) {
      fail(Status::Syntax, "pair=" + token);
    }
    string key = lower_text(token.substr(0, sep));
    string value = token.substr(sep + 1);
    if (key.empty() || value.empty() || lex_has(result, key)) {
      fail(Status::Syntax, "key=" + key);
    }
    result.pairs.push_back(TokenPair{key, value});
  }
  return result;
}

void engine::lex_check(const ParseLine &line, const vector<string> &allowed,
                       const vector<string> &required) {
  for (const TokenPair &pair : line.pairs) {
    if (find(allowed.begin(), allowed.end(), pair.key) == allowed.end()) {
      fail(Status::Syntax, "key=" + pair.key);
    }
  }
  for (const string &key : required) {
    if (!lex_has(line, key)) {
      fail(Status::BadArg, "missing=" + key);
    }
  }
}

i64 engine::lex_int(const ParseLine &line, const string &key, i64 low,
                    i64 high) {
  string text = lex_value(line, key);
  for (char ch : text) {
    if (ch < '0' || ch > '9') {
      fail(Status::BadArg, "int=" + key);
    }
  }
  i64 value = 0;
  try {
    value = static_cast<i64>(stoll(text));
  } catch (const exception &) {
    fail(Status::BadArg, "range=" + key);
  }
  if (value < low || value > high) {
    fail(Status::BadArg, "range=" + key);
  }
  return value;
}

string engine::lex_name(const ParseLine &line, const string &key,
                        size_t limit) {
  string text = lex_value(line, key);
  if (text.size() > limit || !ascii_name(text)) {
    fail(Status::BadArg, "name=" + key);
  }
  return lower_text(text);
}
