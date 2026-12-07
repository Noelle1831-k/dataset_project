#include "common.hpp"
#include <cctype>

namespace engine {
ProtocolError::ProtocolError(std::string value) : code(std::move(value)) {}
const char* ProtocolError::what() const noexcept { return code.c_str(); }

namespace lex {
namespace {
bool is_space(char ch) {
  return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

bool valid_integer(const std::string& raw) {
  size_t start = (!raw.empty() && raw[0] == '-') ? 1 : 0;
  if (start >= raw.size()) return false;
  for (size_t index = start; index < raw.size(); ++index) {
    if (raw[index] < '0' || raw[index] > '9') return false;
  }
  return true;
}
}  // namespace

Tokens split_line(const std::string& line) {
  std::vector<std::string> words;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && is_space(line[index])) ++index;
    if (index >= line.size()) break;
    size_t start = index;
    while (index < line.size() && !is_space(line[index])) ++index;
    words.push_back(line.substr(start, index - start));
  }
  if (words.empty()) throw ProtocolError("SYNTAX");
  std::string command = words.front();
  for (char& ch : command) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
  return Tokens{command, std::vector<std::string>(words.begin() + 1, words.end())};
}

ArgMap decode_pairs(const std::vector<std::string>& parts) {
  ArgMap pairs;
  for (const std::string& part : parts) {
    size_t equals = part.find('=');
    if (equals == std::string::npos || part.find('=', equals + 1) != std::string::npos) {
      throw ProtocolError("SYNTAX");
    }
    std::string key = part.substr(0, equals);
    std::string value = part.substr(equals + 1);
    for (char& ch : key) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    if (key.empty() || value.empty()) throw ProtocolError("SYNTAX");
    if (pairs.count(key) != 0) throw ProtocolError("SYNTAX");
    pairs.emplace(key, value);
  }
  return pairs;
}

void ensure_keys(const ArgMap& pairs, const std::vector<std::string>& allowed) {
  for (const auto& entry : pairs) {
    if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      throw ProtocolError("BAD_ARG");
    }
  }
}

i64 read_int(const ArgMap& pairs, const std::string& name,
             std::optional<i64> fallback, std::optional<i64> low,
             std::optional<i64> high) {
  auto found = pairs.find(name);
  if (found == pairs.end()) {
    if (!fallback.has_value()) throw ProtocolError("BAD_ARG");
    return *fallback;
  }
  if (!valid_integer(found->second)) throw ProtocolError("BAD_ARG");
  i64 value = 0;
  try {
    value = std::stoll(found->second);
  } catch (const std::exception&) {
    throw ProtocolError("BAD_ARG");
  }
  if (low.has_value() && value < *low) throw ProtocolError("RANGE");
  if (high.has_value() && value > *high) throw ProtocolError("RANGE");
  return value;
}

std::string read_enum(const ArgMap& pairs, const std::string& name,
                      const std::vector<std::string>& choices,
                      std::optional<std::string> fallback) {
  auto found = pairs.find(name);
  if (found == pairs.end()) {
    if (!fallback.has_value()) throw ProtocolError("BAD_ARG");
    return *fallback;
  }
  if (std::find(choices.begin(), choices.end(), found->second) == choices.end()) {
    throw ProtocolError("BAD_ARG");
  }
  return found->second;
}

std::string read_id(const ArgMap& pairs, const std::string& name) {
  auto found = pairs.find(name);
  if (found == pairs.end()) throw ProtocolError("BAD_ARG");
  const std::string& value = found->second;
  if (value.empty() || value.size() > 12) throw ProtocolError("BAD_ARG");
  for (char ch : value) {
    bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
    bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_') throw ProtocolError("BAD_ARG");
  }
  return value;
}
}  // namespace lex
}  // namespace engine
