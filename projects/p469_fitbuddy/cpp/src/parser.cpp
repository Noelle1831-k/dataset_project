#include "app.hpp"

namespace fb {

static const char *MUSCLES[6] = {"chest", "back", "legs", "shoulders", "arms", "core"};

std::vector<std::string> tokenize(const std::string &line) {
  std::vector<std::string> out;
  std::string cur;
  for (size_t i = 0; i < line.size(); ++i) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
      if (!cur.empty()) {
        out.push_back(cur);
        cur.clear();
      }
    } else {
      cur.push_back(ch);
    }
  }
  if (!cur.empty()) {
    out.push_back(cur);
  }
  return out;
}

bool parseInt(const std::string &tok, long long &out) {
  if (tok.empty()) {
    return false;
  }
  size_t start = 0;
  if (tok[0] == '+' || tok[0] == '-') {
    start = 1;
  }
  if (start >= tok.size()) {
    return false;
  }
  for (size_t i = start; i < tok.size(); ++i) {
    if (tok[i] < '0' || tok[i] > '9') {
      return false;
    }
  }
  long long value = std::strtoll(tok.c_str(), nullptr, 10);
  out = value;
  return true;
}

bool inRange(long long value, long long low, long long high) {
  return value >= low && value <= high;
}

bool validId(const std::string &text) {
  if (text.empty() || text.size() > 16) {
    return false;
  }
  for (size_t i = 0; i < text.size(); ++i) {
    char ch = text[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !digit && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

bool parseMuscle(const std::string &text, std::string &out) {
  for (int i = 0; i < 6; ++i) {
    if (text == MUSCLES[i]) {
      out = text;
      return true;
    }
  }
  return false;
}

bool parseEquip(const std::string &text, int &out) {
  if (text == "none") {
    out = 0;
    return true;
  }
  if (text == "dumbbell") {
    out = 1;
    return true;
  }
  if (text == "barbell") {
    out = 2;
    return true;
  }
  if (text == "machine") {
    out = 3;
    return true;
  }
  return false;
}

bool parseLevel(const std::string &text, int &out) {
  if (text == "beginner") {
    out = 1;
    return true;
  }
  if (text == "intermediate") {
    out = 2;
    return true;
  }
  if (text == "advanced") {
    out = 3;
    return true;
  }
  return false;
}

bool parseGoal(const std::string &text, std::string &out) {
  if (text == "loss" || text == "gain" || text == "endurance") {
    out = text;
    return true;
  }
  return false;
}

int intensityCap(int level) {
  if (level == 1) {
    return 2;
  }
  if (level == 2) {
    return 3;
  }
  return 5;
}

}  // namespace fb
