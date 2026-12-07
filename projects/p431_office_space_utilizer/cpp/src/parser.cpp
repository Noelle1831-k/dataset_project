#include "app.hpp"

using namespace std;

namespace app {

static bool is_alnum(char ch) {
  if (ch >= '0' && ch <= '9') {
    return true;
  }
  if (ch >= 'A' && ch <= 'Z') {
    return true;
  }
  return ch >= 'a' && ch <= 'z';
}

string trim(const string &text) {
  size_t first = 0;
  while (first < text.size() && (text[first] == ' ' || text[first] == '\t' || text[first] == '\r')) {
    first += 1;
  }
  size_t last = text.size();
  while (last > first && (text[last - 1] == ' ' || text[last - 1] == '\t' || text[last - 1] == '\r')) {
    last -= 1;
  }
  return text.substr(first, last - first);
}

vector<string> tokenize(const string &line) {
  vector<string> parts;
  string chunk;
  for (size_t i = 0; i < line.size(); ++i) {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      if (!chunk.empty()) {
        parts.push_back(chunk);
        chunk.clear();
      }
      continue;
    }
    chunk.push_back(ch);
  }
  if (!chunk.empty()) {
    parts.push_back(chunk);
  }
  return parts;
}

bool valid_name(const string &text) {
  if (text.empty() || static_cast<int>(text.size()) > MAX_NAME) {
    return false;
  }
  if (!is_alnum(text[0])) {
    return false;
  }
  for (size_t i = 1; i < text.size(); ++i) {
    char ch = text[i];
    if (is_alnum(ch) || ch == '_' || ch == '-') {
      continue;
    }
    return false;
  }
  return true;
}

bool parse_int(const string &text, int low, int high, int &out) {
  if (text.empty() || text.size() > 9) {
    return false;
  }
  long long value = 0;
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
    value = value * 10 + (text[i] - '0');
  }
  if (text.size() > 1 && text[0] == '0') {
    return false;
  }
  if (value < low || value > high) {
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

string parse_room_args(const vector<string> &parts, Room &room) {
  if (parts.size() != 5) {
    return ERR_ARG;
  }
  if (!valid_name(parts[1]) || !valid_name(parts[2])) {
    return ERR_ID;
  }
  int capacity = 0;
  if (!parse_int(parts[3], 1, 100000, capacity)) {
    return ERR_RANGE;
  }
  int area = 0;
  if (!parse_int(parts[4], 1, 1000000, area)) {
    return ERR_RANGE;
  }
  room.id = parts[1];
  room.zone = parts[2];
  room.capacity = capacity;
  room.area = area;
  room.occupancy = 0;
  return "";
}

string parse_occ_args(const vector<string> &parts, string &id, int &occupants) {
  if (parts.size() != 3) {
    return ERR_ARG;
  }
  if (!valid_name(parts[1])) {
    return ERR_ID;
  }
  int value = 0;
  if (!parse_int(parts[2], 0, 100000, value)) {
    return ERR_RANGE;
  }
  id = parts[1];
  occupants = value;
  return "";
}

string parse_id_args(const vector<string> &parts, int expect, string &id) {
  if (static_cast<int>(parts.size()) != expect) {
    return ERR_ARG;
  }
  if (!valid_name(parts[1])) {
    return ERR_ID;
  }
  id = parts[1];
  return "";
}

}  // namespace app
