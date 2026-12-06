#include "app.hpp"

#include <cctype>

const char *KIND_NAMES[KIND_COUNT] = {"PLANET", "MOON", "DWARF", "COMET", "ASTEROID"};
const char *METRIC_NAMES[METRIC_COUNT] = {"radius", "distance", "orbit", "year"};

vector<string> tokenize(const string &line) {
  vector<string> tokens;
  size_t index = 0;
  while (index < line.size()) {
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
      index += 1;
    }
    if (index >= line.size()) {
      break;
    }
    size_t start = index;
    while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
      index += 1;
    }
    tokens.push_back(line.substr(start, index - start));
  }
  return tokens;
}

bool isIntToken(const string &tok) {
  if (tok.empty()) {
    return false;
  }
  size_t index = (tok[0] == '+' || tok[0] == '-') ? 1 : 0;
  if (index >= tok.size()) {
    return false;
  }
  while (index < tok.size()) {
    if (tok[index] < '0' || tok[index] > '9') {
      return false;
    }
    index += 1;
  }
  return true;
}

bool parseIntStrict(const string &tok, ll &out) {
  if (!isIntToken(tok)) {
    return false;
  }
  bool negative = tok[0] == '-';
  size_t index = (tok[0] == '+' || tok[0] == '-') ? 1 : 0;
  ll value = 0;
  while (index < tok.size()) {
    int digit = tok[index] - '0';
    if (value > (INT_LIMIT - digit) / 10) {
      return false;
    }
    value = value * 10 + digit;
    index += 1;
  }
  out = negative ? -value : value;
  return true;
}

bool validId(const string &value) {
  if (value.empty() || value.size() > 24) {
    return false;
  }
  for (size_t i = 0; i < value.size(); i += 1) {
    char ch = value[i];
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

bool validName(const string &value) {
  if (value.empty() || value.size() > 32) {
    return false;
  }
  for (size_t i = 0; i < value.size(); i += 1) {
    int code = static_cast<unsigned char>(value[i]);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

bool validKind(const string &value) {
  for (int i = 0; i < KIND_COUNT; i += 1) {
    if (value == KIND_NAMES[i]) {
      return true;
    }
  }
  return false;
}

bool validMetric(const string &value) {
  for (int i = 0; i < METRIC_COUNT; i += 1) {
    if (value == METRIC_NAMES[i]) {
      return true;
    }
  }
  return false;
}

bool validField(const string &value) {
  return value == "name" || value == "kind" || value == "parent" ||
         value == "orbit_days" || value == "radius_km" ||
         value == "distance_km" || value == "discovered";
}

ll metricValue(const Body &body, const string &metric) {
  if (metric == "radius") {
    return body.radius;
  }
  if (metric == "distance") {
    return body.distance;
  }
  if (metric == "orbit") {
    return body.orbit;
  }
  return body.discovered;
}
