#include "common.hpp"

namespace engine {

std::string status_text(Status status) {
  switch (status) {
    case Status::Ok:
      return "OK";
    case Status::Syntax:
      return "ERR SYNTAX";
    case Status::BadArg:
      return "ERR ARG";
    case Status::Dup:
      return "ERR DUP";
    case Status::NotFound:
      return "ERR NOT_FOUND";
    case Status::Empty:
      return "ERR EMPTY";
    case Status::Limit:
      return "ERR LIMIT";
  }
  return "ERR SYNTAX";
}

std::string upper(std::string text) {
  for (char& ch : text) {
    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
  }
  return text;
}

std::string lower(std::string text) {
  for (char& ch : text) {
    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
  }
  return text;
}

std::vector<std::string> split_tokens(const std::string& raw) {
  std::istringstream stream(raw);
  std::vector<std::string> tokens;
  std::string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  return tokens;
}

bool parse_line(const std::string& raw, Line& out) {
  std::vector<std::string> tokens = split_tokens(raw);
  if (tokens.empty()) {
    return false;
  }
  if (tokens[0].front() == '#') {
    return false;
  }
  out.verb = upper(tokens[0]);
  out.args.assign(tokens.begin() + 1, tokens.end());
  return true;
}

bool valid_id(const std::string& text) {
  if (text.empty() || text.size() > 12) {
    return false;
  }
  if (!std::isalpha(static_cast<unsigned char>(text[0]))) {
    return false;
  }
  for (std::size_t i = 1; i < text.size(); ++i) {
    char ch = text[i];
    if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
      return false;
    }
  }
  return true;
}

bool parse_int(const std::string& text, i64 low, i64 high, i64& out) {
  if (text.empty()) {
    return false;
  }
  std::size_t start = 0;
  if (text[0] == '+' || text[0] == '-') {
    start = 1;
  }
  if (start >= text.size()) {
    return false;
  }
  for (std::size_t i = start; i < text.size(); ++i) {
    if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
      return false;
    }
  }
  char* end = nullptr;
  i64 value = std::strtoll(text.c_str(), &end, 10);
  if (end == nullptr || *end != '\0') {
    return false;
  }
  if (value < low || value > high) {
    return false;
  }
  out = value;
  return true;
}

Status check_arity(const Line& line, std::size_t expected) {
  if (line.args.size() != expected) {
    return Status::Syntax;
  }
  return Status::Ok;
}

}  // namespace engine
