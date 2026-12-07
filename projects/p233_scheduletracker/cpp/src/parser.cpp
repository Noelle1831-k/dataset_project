#include "app.hpp"

CommandError::CommandError(const std::string &value) : code(value) {}

const char *CommandError::what() const noexcept {
  return code.c_str();
}

std::vector<std::string> tokenize(const std::string &line) {
  std::vector<std::string> tokens;
  std::string current;
  for (std::size_t i = 0; i < line.size(); ++i) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
      continue;
    }
    current.push_back(ch);
  }
  if (!current.empty()) {
    tokens.push_back(current);
  }
  return tokens;
}

bool isIntToken(const std::string &text) {
  if (text.empty()) {
    return false;
  }
  std::size_t pos = 0;
  if (text[0] == '+' || text[0] == '-') {
    pos = 1;
  }
  if (pos >= text.size()) {
    return false;
  }
  while (pos < text.size()) {
    char ch = text[pos];
    if (ch < '0' || ch > '9') {
      return false;
    }
    pos += 1;
  }
  return true;
}

long long parseInteger(const std::string &text) {
  if (!isIntToken(text)) {
    throw CommandError("E_ARG");
  }
  bool negative = text[0] == '-';
  std::size_t pos = 0;
  if (text[0] == '+' || text[0] == '-') {
    pos = 1;
  }
  long long value = 0;
  while (pos < text.size()) {
    int digit = text[pos] - '0';
    if (value > 400000000000000000LL) {
      value = 400000000000000000LL;
    } else {
      value = value * 10 + digit;
    }
    pos += 1;
  }
  return negative ? -value : value;
}

bool validId(const std::string &text) {
  if (text.empty() || static_cast<long long>(text.size()) > MAX_ID) {
    return false;
  }
  for (std::size_t i = 0; i < text.size(); ++i) {
    char ch = text[i];
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    bool extra = ch == '_' || ch == '-';
    if (!letter && !digit && !extra) {
      return false;
    }
  }
  return true;
}

bool validTitle(const std::string &text) {
  if (text.empty() || static_cast<long long>(text.size()) > MAX_TITLE) {
    return false;
  }
  for (std::size_t i = 0; i < text.size(); ++i) {
    char ch = text[i];
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    bool extra = ch == '_' || ch == '-' || ch == '.';
    if (!letter && !digit && !extra) {
      return false;
    }
  }
  return true;
}

std::string requireId(const std::string &text) {
  if (!validId(text)) {
    throw CommandError("E_ARG");
  }
  return text;
}

long long checkDay(long long value) {
  if (value < 0 || value > MAX_DAY) {
    throw CommandError("E_DOMAIN");
  }
  return value;
}

long long checkSpan(long long start, long long dur) {
  if (start < 0 || start > MAX_END || dur < 1 || dur > MAX_DUR) {
    throw CommandError("E_DOMAIN");
  }
  if (start + dur > MAX_END) {
    throw CommandError("E_DOMAIN");
  }
  return start + dur;
}

long long checkPrio(long long value) {
  if (value < 1 || value > MAX_PRIO) {
    throw CommandError("E_DOMAIN");
  }
  return value;
}

bool parseStatus(const std::string &text) {
  if (text == "OPEN") {
    return false;
  }
  if (text == "DONE") {
    return true;
  }
  throw CommandError("E_ARG");
}

std::string toUpper(const std::string &text) {
  std::string result = text;
  for (std::size_t i = 0; i < result.size(); ++i) {
    if (result[i] >= 'a' && result[i] <= 'z') {
      result[i] = result[i] - 'a' + 'A';
    }
  }
  return result;
}
