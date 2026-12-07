#include "common.hpp"

#include <cctype>

namespace engine {

std::vector<std::string> split_line(const std::string &line) {
  std::vector<std::string> parts;
  std::string current;
  for (size_t index = 0; index < line.size(); ++index) {
    char ch = line[index];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      if (!current.empty()) {
        parts.push_back(current);
        current.clear();
      }
      continue;
    }
    current.push_back(ch);
  }
  if (!current.empty()) {
    parts.push_back(current);
  }
  if (parts.empty()) {
    throw Fault{"SYNTAX"};
  }
  return parts;
}

FieldMap decode_fields(const std::vector<std::string> &tokens) {
  FieldMap fields;
  if (tokens.size() > 8) {
    throw Fault{"SYNTAX"};
  }
  for (const std::string &token : tokens) {
    size_t at = token.find('=');
    if (at == std::string::npos || token.find('=', at + 1) != std::string::npos) {
      throw Fault{"SYNTAX"};
    }
    std::string key = token.substr(0, at);
    std::string value = token.substr(at + 1);
    if (key.empty() || value.empty()) {
      throw Fault{"SYNTAX"};
    }
    for (char &ch : key) {
      ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    if (fields.count(key) > 0) {
      throw Fault{"SYNTAX"};
    }
    fields[key] = value;
  }
  return fields;
}

void require_keys(const FieldMap &fields, const std::vector<std::string> &allowed) {
  for (const auto &entry : fields) {
    bool found = false;
    for (const std::string &name : allowed) {
      if (name == entry.first) {
        found = true;
        break;
      }
    }
    if (!found) {
      throw Fault{"SYNTAX"};
    }
  }
}

bool scan_int(const std::string &raw, i64 &out) {
  bool negative = raw.size() > 0 && raw[0] == '-';
  size_t start = negative ? 1 : 0;
  if (raw.size() <= start || raw.size() - start > 12) {
    return false;
  }
  i64 total = 0;
  for (size_t index = start; index < raw.size(); ++index) {
    char ch = raw[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    total = total * 10 + static_cast<i64>(ch - '0');
  }
  out = negative ? -total : total;
  return true;
}

i64 read_int(const FieldMap &fields, const std::string &key, i64 low, i64 high,
             bool required, i64 fallback) {
  FieldMap::const_iterator it = fields.find(key);
  if (it == fields.end()) {
    if (!required) {
      return fallback;
    }
    throw Fault{"ARG_MISSING"};
  }
  i64 value = 0;
  if (!scan_int(it->second, value)) {
    throw Fault{"BAD_INT"};
  }
  if (value < low || value > high) {
    throw Fault{"RANGE"};
  }
  return value;
}

std::string read_word(const FieldMap &fields, const std::string &key,
                      size_t low, size_t high) {
  FieldMap::const_iterator it = fields.find(key);
  if (it == fields.end()) {
    throw Fault{"ARG_MISSING"};
  }
  const std::string &raw = it->second;
  if (raw.size() < low || raw.size() > high) {
    throw Fault{"BAD_TEXT"};
  }
  for (char ch : raw) {
    bool safe = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
    if (!safe) {
      throw Fault{"BAD_TEXT"};
    }
  }
  return raw;
}

std::string read_enum(const FieldMap &fields, const std::string &key,
                      const std::vector<std::string> &table,
                      const std::string &code) {
  FieldMap::const_iterator it = fields.find(key);
  if (it == fields.end()) {
    throw Fault{"ARG_MISSING"};
  }
  std::string raw = it->second;
  for (char &ch : raw) {
    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
  }
  for (const std::string &candidate : table) {
    if (candidate == raw) {
      return raw;
    }
  }
  throw Fault{code};
}

} // namespace engine
