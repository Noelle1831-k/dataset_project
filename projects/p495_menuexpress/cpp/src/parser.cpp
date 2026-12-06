#include "app.hpp"

using namespace std;

vector<string> splitTokens(const string &line) {
  vector<string> out;
  string cur = "";
  for (size_t i = 0; i < line.size(); i += 1) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      if (!cur.empty()) {
        out.push_back(cur);
        cur = "";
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

bool parseInteger(const string &text, long long &value) {
  if (text.empty()) {
    return false;
  }
  string body = text;
  long long sign = 1;
  if (!body.empty() && body[0] == '-') {
    sign = -1;
    body = body.substr(1);
  } else if (!body.empty() && body[0] == '+') {
    return false;
  }
  if (body.empty() || body.size() > 10) {
    return false;
  }
  for (size_t i = 0; i < body.size(); i += 1) {
    char ch = body[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
  }
  long long parsed = 0;
  for (size_t i = 0; i < body.size(); i += 1) {
    parsed = parsed * 10 + (body[i] - '0');
  }
  parsed *= sign;
  if (parsed < -MAX_INT || parsed > MAX_INT) {
    return false;
  }
  value = parsed;
  return true;
}

static bool inCharset(const string &text, const string &allowed, int low, int high) {
  if ((int)text.size() < low || (int)text.size() > high) {
    return false;
  }
  for (size_t i = 0; i < text.size(); i += 1) {
    if (allowed.find(text[i]) == string::npos) {
      return false;
    }
  }
  return true;
}

bool validId(const string &text) {
  return inCharset(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_", 1, 12);
}

bool validName(const string &text) {
  return inCharset(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-", 1, 16);
}

bool validTag(const string &text) {
  return inCharset(text, "abcdefghijklmnopqrstuvwxyz0123456789_", 1, 10);
}

bool validMode(const string &text) {
  return text == "delivery" || text == "pickup";
}
