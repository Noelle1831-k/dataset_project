#include "common.hpp"

namespace engine {

static bool is_space(char ch) {
  return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

std::vector<std::string> split_tokens(const std::string &line) {
  if (line.size() > 512) {
    throw LexError("SYNTAX");
  }
  std::vector<std::string> tokens;
  std::size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && is_space(line[index])) {
      ++index;
    }
    std::size_t start = index;
    while (index < line.size() && !is_space(line[index])) {
      ++index;
    }
    if (index > start) {
      tokens.push_back(line.substr(start, index - start));
    }
  }
  return tokens;
}

std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &tokens) {
  std::map<std::string, std::string> pairs;
  for (const std::string &token : tokens) {
    std::size_t pos = token.find('=');
    if (pos == std::string::npos || token.find('=', pos + 1) != std::string::npos ||
        pos == 0 || pos + 1 >= token.size()) {
      throw LexError("SYNTAX");
    }
    std::string key = token.substr(0, pos);
    std::string value = token.substr(pos + 1);
    if (pairs.count(key) != 0) {
      throw LexError("SYNTAX");
    }
    pairs[key] = value;
  }
  return pairs;
}

void require_pairs(const std::map<std::string, std::string> &pairs,
                   const std::vector<std::string> &allowed,
                   const std::vector<std::string> &required) {
  for (const auto &item : pairs) {
    if (std::find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
      throw LexError("ARG");
    }
  }
  for (const std::string &key : required) {
    if (pairs.count(key) == 0) {
      throw LexError("ARG");
    }
  }
}

i64 decode_int(const std::string &text, i64 low, i64 high) {
  if (text.empty()) {
    throw LexError("ARG");
  }
  std::size_t index = 0;
  bool negative = text[0] == '-';
  if (negative) {
    index = 1;
  }
  if (index >= text.size()) {
    throw LexError("ARG");
  }
  i64 value = 0;
  for (; index < text.size(); ++index) {
    char ch = text[index];
    if (!std::isdigit(static_cast<unsigned char>(ch))) {
      throw LexError("ARG");
    }
    int digit = ch - '0';
    if (value > (9223372036854775807LL - digit) / 10) {
      throw LexError("ARG");
    }
    value = value * 10 + digit;
  }
  if (negative) {
    value = -value;
  }
  if (value < low || value > high) {
    throw LexError("ARG");
  }
  return value;
}

std::string decode_id(const std::string &text) {
  if (text.empty() || text.size() > 16) {
    throw LexError("ARG");
  }
  for (char ch : text) {
    if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
      throw LexError("ARG");
    }
  }
  return text;
}

std::string decode_choice(const std::string &text, const std::vector<std::string> &allowed) {
  if (std::find(allowed.begin(), allowed.end(), text) == allowed.end()) {
    throw LexError("ARG");
  }
  return text;
}

}  // namespace engine
