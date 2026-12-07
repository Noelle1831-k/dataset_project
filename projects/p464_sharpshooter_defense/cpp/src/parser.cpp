#include "app.hpp"

const Rifle RIFLES[3] = {
    {"MK1", 2, 6, 7500, 40},
    {"MK2", 3, 9, 8000, 90},
    {"M24", 5, 12, 8500, 160},
};

std::vector<std::string> tokenize(const std::string& line) {
  std::vector<std::string> parts;
  std::string buf;
  for (size_t i = 0; i < line.size(); i += 1) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t') {
      if (!buf.empty()) {
        parts.push_back(buf);
        buf.clear();
      }
    } else {
      buf.push_back(ch);
    }
  }
  if (!buf.empty()) {
    parts.push_back(buf);
  }
  return parts;
}

bool parse_integer(const std::string& text, int& out) {
  if (text.empty()) {
    return false;
  }
  int sign = 1;
  size_t start = 0;
  if (text[0] == '+' || text[0] == '-') {
    if (text[0] == '-') {
      sign = -1;
    }
    start = 1;
  }
  if (start >= text.size() || text.size() - start > 12) {
    return false;
  }
  long long total = 0;
  for (size_t i = start; i < text.size(); i += 1) {
    char ch = text[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    total = total * 10 + (ch - '0');
    if (total > 100000000LL) {
      return false;
    }
  }
  out = static_cast<int>(sign * total);
  return true;
}

bool valid_id(const std::string& text) {
  if (text.empty() || text.size() > 16) {
    return false;
  }
  for (size_t i = 0; i < text.size(); i += 1) {
    char ch = text[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool upper = ch >= 'A' && ch <= 'Z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !upper && !digit && ch != '_') {
      return false;
    }
  }
  return true;
}

int find_rifle(const std::string& name) {
  for (int i = 0; i < 3; i += 1) {
    if (RIFLES[i].name == name) {
      return i;
    }
  }
  return -1;
}

bool in_bounds(const State& state, int x, int y) {
  if (!state.inited) {
    return false;
  }
  return x >= 0 && x < state.w && y >= 0 && y < state.h;
}
