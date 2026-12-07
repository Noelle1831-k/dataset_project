#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const i64 kOverflowGuard = 922337203685477580LL;
const string kNameExtras = "_.-";
}  // namespace

bool engine::tokenize(const string &line, vector<string> &tokens) {
  tokens.clear();
  std::istringstream stream(line);
  string token;
  while (stream >> token) {
    tokens.push_back(token);
    if (static_cast<int>(tokens.size()) > kMaxTokens) {
      throw Failure{"BAD_SYNTAX"};
    }
  }
  return !tokens.empty();
}

string engine::command_of(const vector<string> &tokens) {
  string word = tokens.front();
  for (size_t index = 0; index < word.size(); ++index) {
    word[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(word[index])));
  }
  return word;
}

map<string, string> engine::parse_pairs(const vector<string> &tokens,
                                        const vector<string> &allowed) {
  map<string, string> pairs;
  for (size_t index = 1; index < tokens.size(); ++index) {
    const string &token = tokens[index];
    size_t split = token.find('=');
    if (split == string::npos || split == 0 || split + 1 == token.size() ||
        token.find('=', split + 1) != string::npos) {
      throw Failure{"BAD_SYNTAX"};
    }
    string key = token.substr(0, split);
    string value = token.substr(split + 1);
    if (std::find(allowed.begin(), allowed.end(), key) == allowed.end()) {
      throw Failure{"BAD_ARG"};
    }
    if (pairs.find(key) != pairs.end()) {
      throw Failure{"BAD_ARG"};
    }
    pairs[key] = value;
  }
  return pairs;
}

void engine::require_keys(const map<string, string> &pairs, const vector<string> &keys) {
  for (const string &key : keys) {
    if (pairs.find(key) == pairs.end()) {
      throw Failure{"BAD_ARG"};
    }
  }
}

i64 engine::decode_int(const string &text, i64 low, i64 high) {
  size_t index = 0;
  bool negative = false;
  if (index < text.size() && (text[index] == '+' || text[index] == '-')) {
    negative = text[index] == '-';
    ++index;
  }
  if (index >= text.size()) {
    throw Failure{"BAD_ARG"};
  }
  i64 value = 0;
  for (; index < text.size(); ++index) {
    char digit = text[index];
    if (digit < '0' || digit > '9') {
      throw Failure{"BAD_ARG"};
    }
    if (value > kOverflowGuard / 10) {
      throw Failure{"BAD_ARG"};
    }
    value = value * 10 + static_cast<i64>(digit - '0');
  }
  if (negative) {
    value = -value;
  }
  if (value < low || value > high) {
    throw Failure{"BAD_ARG"};
  }
  return value;
}

string engine::decode_name(const string &text) {
  if (text.empty() || text.size() > 24) {
    throw Failure{"BAD_ARG"};
  }
  unsigned char first = static_cast<unsigned char>(text[0]);
  if (!std::isalpha(first)) {
    throw Failure{"BAD_ARG"};
  }
  for (size_t index = 1; index < text.size(); ++index) {
    unsigned char letter = static_cast<unsigned char>(text[index]);
    if (!std::isalnum(letter) && kNameExtras.find(static_cast<char>(letter)) == string::npos) {
      throw Failure{"BAD_ARG"};
    }
  }
  return text;
}

string engine::decode_choice(const string &text, const vector<string> &options) {
  if (std::find(options.begin(), options.end(), text) == options.end()) {
    throw Failure{"BAD_ARG"};
  }
  return text;
}
