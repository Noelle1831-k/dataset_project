#include "app.hpp"

#include <sstream>

long long parseInteger(const std::string &token) {
  std::string body = token;
  if (!body.empty() && body[0] == '+') {
    body = body.substr(1);
  }
  if (body.empty()) {
    throw CommandError("ERR ARG");
  }
  std::size_t idx = 0;
  while (idx < body.size()) {
    char ch = body[idx];
    if (ch < '0' || ch > '9') {
      throw CommandError("ERR ARG");
    }
    idx += 1;
  }
  try {
    return std::stoll(body);
  } catch (...) {
    throw CommandError("ERR RANGE");
  }
}

long long parseBounded(const std::string &token, long long low, long long high) {
  long long value = parseInteger(token);
  if (value < low || value > high) {
    throw CommandError("ERR RANGE");
  }
  return value;
}

std::string parseWord(const std::string &token, const std::string &code,
                      std::size_t maxLen, bool digits) {
  if (token.empty() || token.size() > maxLen) {
    throw CommandError(code);
  }
  std::size_t idx = 0;
  while (idx < token.size()) {
    char ch = token[idx];
    if (ch >= 'a' && ch <= 'z') {
      idx += 1;
      continue;
    }
    if (digits && ch >= '0' && ch <= '9') {
      idx += 1;
      continue;
    }
    throw CommandError(code);
  }
  return token;
}

void expectArity(const std::vector<std::string> &tokens, std::size_t count) {
  if (tokens.size() != count) {
    throw CommandError("ERR SYNTAX");
  }
}

std::vector<std::string> splitTokens(const std::string &line) {
  std::vector<std::string> tokens;
  std::istringstream input(line);
  std::string piece;
  while (input >> piece) {
    tokens.push_back(piece);
  }
  return tokens;
}
