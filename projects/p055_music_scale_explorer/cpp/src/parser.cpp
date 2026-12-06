#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
  std::vector<std::string> tokens;
  std::size_t pos = 0;
  while (pos < line.size()) {
    while (pos < line.size()) {
      char ch = line[pos];
      if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
        break;
      }
      pos += 1;
    }
    std::size_t start = pos;
    while (pos < line.size()) {
      char ch = line[pos];
      if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        break;
      }
      pos += 1;
    }
    if (pos > start) {
      tokens.push_back(line.substr(start, pos - start));
    }
  }
  return tokens;
}

bool parseInteger(const std::string &token, long long &out) {
  if (token.empty()) {
    return false;
  }
  std::size_t pos = 0;
  long long sign = 1;
  if (token[0] == '-') {
    sign = -1;
    pos = 1;
  } else if (token[0] == '+') {
    pos = 1;
  }
  if (pos >= token.size()) {
    return false;
  }
  for (std::size_t i = pos; i < token.size(); i += 1) {
    char ch = token[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
  }
  long long value = 0;
  for (std::size_t i = pos; i < token.size(); i += 1) {
    value = value * 10 + (token[i] - '0');
  }
  out = sign * value;
  return true;
}

bool isIdent(const std::string &token, int maxLen) {
  if (token.empty()) {
    return false;
  }
  if (static_cast<int>(token.size()) > maxLen) {
    return false;
  }
  for (std::size_t i = 0; i < token.size(); i += 1) {
    char ch = token[i];
    bool alnum = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                 (ch >= '0' && ch <= '9');
    if (!alnum && ch != '_') {
      return false;
    }
  }
  return token[0] != '_';
}

bool parseDegrees(const std::string &token, std::vector<int> &out) {
  out.clear();
  if (token.empty()) {
    return false;
  }
  std::size_t pos = 0;
  while (pos <= token.size()) {
    std::size_t comma = token.find(',', pos);
    if (comma == std::string::npos) {
      comma = token.size();
    }
    std::string chunk = token.substr(pos, comma - pos);
    long long value = 0;
    if (!parseInteger(chunk, value)) {
      return false;
    }
    if (value < -1000000 || value > 1000000) {
      return false;
    }
    out.push_back(static_cast<int>(value));
    if (comma == token.size()) {
      break;
    }
    pos = comma + 1;
  }
  return true;
}

bool checkDegrees(const std::vector<int> &values) {
  if (values.size() < 3 || values.size() > 8) {
    return false;
  }
  if (values[0] != 0) {
    return false;
  }
  int prev = values[0];
  for (std::size_t i = 1; i < values.size(); i += 1) {
    int cur = values[i];
    if (cur < 0 || cur > 11) {
      return false;
    }
    if (cur <= prev) {
      return false;
    }
    prev = cur;
  }
  return true;
}
