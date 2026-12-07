#include "app.hpp"

static const char *SLOTS[] = {"head", "body", "wings", "tail"};
static const char *COLORS[] = {"red", "blue", "green", "violet", "gold", "silver"};
static const char *PATTERNS[] = {"plain", "striped", "spotted", "swirl"};
static const char *METRICS[] = {"power", "agility", "charm", "cost", "total"};

vector<string> tokenize(const string &line) {
  vector<string> toks;
  string cur;
  for (size_t i = 0; i < line.size(); ++i) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
        ch == '\v' || ch == '\f') {
      if (!cur.empty()) {
        toks.push_back(cur);
        cur.clear();
      }
      continue;
    }
    cur.push_back(ch);
  }
  if (!cur.empty()) {
    toks.push_back(cur);
  }
  return toks;
}

bool parseUint(const string &tok, long long &out) {
  if (tok.empty()) {
    return false;
  }
  long long value = 0;
  for (size_t i = 0; i < tok.size(); ++i) {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    if (value > 1000000000LL) {
      value = 1000000001LL;
      continue;
    }
    value = value * 10 + (long long)(ch - '0');
  }
  out = value;
  return true;
}

bool validId(const string &tok) {
  if (tok.size() < 1 || tok.size() > 16) {
    return false;
  }
  if (tok[0] == '_') {
    return false;
  }
  for (size_t i = 0; i < tok.size(); ++i) {
    char ch = tok[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    bool under = ch == '_';
    if (!lower && !digit && !under) {
      return false;
    }
  }
  return true;
}

bool validName(const string &tok) {
  if (tok.size() < 1 || tok.size() > 12) {
    return false;
  }
  for (size_t i = 0; i < tok.size(); ++i) {
    char ch = tok[i];
    bool upper = ch >= 'A' && ch <= 'Z';
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    bool under = ch == '_';
    if (!upper && !lower && !digit && !under) {
      return false;
    }
  }
  return true;
}

bool parsePartChecked(const string &tok, string &name, int &quality,
                      string &code) {
  size_t sep = tok.rfind(':');
  if (sep == string::npos) {
    code = "DOMAIN";
    return false;
  }
  name = tok.substr(0, sep);
  string raw = tok.substr(sep + 1);
  if (!validName(name)) {
    code = "DOMAIN";
    return false;
  }
  long long value = 0;
  if (!parseUint(raw, value)) {
    code = "INT";
    return false;
  }
  if (value < 1 || value > 100) {
    quality = (int)value;
    code = "RANGE";
    return false;
  }
  quality = (int)value;
  code = "";
  return true;
}

int slotIndex(const string &tok) {
  for (int i = 0; i < 4; ++i) {
    if (tok == SLOTS[i]) {
      return i;
    }
  }
  return -1;
}

int colorIndex(const string &tok) {
  for (int i = 0; i < 6; ++i) {
    if (tok == COLORS[i]) {
      return i;
    }
  }
  return -1;
}

int patternIndex(const string &tok) {
  for (int i = 0; i < 4; ++i) {
    if (tok == PATTERNS[i]) {
      return i;
    }
  }
  return -1;
}

int metricIndex(const string &tok) {
  for (int i = 0; i < 5; ++i) {
    if (tok == METRICS[i]) {
      return i;
    }
  }
  return -1;
}

bool inRange(long long value, long long lo, long long hi) {
  return value >= lo && value <= hi;
}
