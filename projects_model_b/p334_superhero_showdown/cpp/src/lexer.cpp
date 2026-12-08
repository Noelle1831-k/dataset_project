#include "common.hpp"

namespace engine {

std::vector<std::string> lex_split(const std::string& line) {
  std::vector<std::string> tokens;
  std::istringstream stream(line);
  std::string token;
  while (stream >> token) {
    tokens.push_back(token);
  }
  return tokens;
}

bool lex_validId(const std::string& text) {
  if (text.empty() || static_cast<i64>(text.size()) > ID_MAX_LEN) {
    return false;
  }
  for (std::size_t i = 0; i < text.size(); ++i) {
    const char ch = text[i];
    const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    const bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

static bool lex_parseInt(const std::string& text, i64& value) {
  if (text.empty()) {
    return false;
  }
  const std::size_t start = text[0] == '-' ? 1 : 0;
  if (start >= text.size() || static_cast<i64>(text.size() - start) > INT_DIGITS_MAX) {
    return false;
  }
  for (std::size_t i = start; i < text.size(); ++i) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
  }
  value = static_cast<i64>(std::strtoll(text.c_str(), nullptr, 10));
  return true;
}

bool lex_decodeKv(const std::vector<std::string>& tokens, Fields& out, std::string& err) {
  out.clear();
  for (std::size_t i = 0; i < tokens.size(); ++i) {
    const std::string& token = tokens[i];
    const std::size_t pos = token.find('=');
    if (pos == std::string::npos || pos == 0 || pos + 1 >= token.size()) {
      err = "SYNTAX";
      return false;
    }
    const std::string key = token.substr(0, pos);
    const std::string value = token.substr(pos + 1);
    if (!lex_validId(key)) {
      err = "SYNTAX";
      return false;
    }
    if (out.find(key) != out.end()) {
      err = "SYNTAX";
      return false;
    }
    out[key] = value;
  }
  return true;
}

TextResult lex_requireField(const Fields& fields, const std::string& key) {
  TextResult result;
  const auto it = fields.find(key);
  if (it == fields.end()) {
    result.status = Status::BadArg;
    result.err = "ARG";
    return result;
  }
  result.value = it->second;
  return result;
}

FieldResult lex_decodeRange(const std::string& text, i64 low, i64 high) {
  FieldResult result;
  i64 value = 0;
  if (!lex_parseInt(text, value)) {
    result.status = Status::BadArg;
    result.err = "TYPE";
    return result;
  }
  if (value < low || value > high) {
    result.status = Status::BadArg;
    result.err = "RANGE";
    return result;
  }
  result.value = value;
  return result;
}

std::string lex_rejectUnknown(const Fields& fields, const std::vector<std::string>& allowed) {
  for (const auto& entry : fields) {
    if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      return "SYNTAX";
    }
  }
  return "";
}

}  // namespace engine
