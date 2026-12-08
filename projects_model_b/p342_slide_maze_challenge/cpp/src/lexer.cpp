#include "common.hpp"
using namespace std;
using namespace engine;

string engine::trimText(const string& raw) {
  size_t begin = 0;
  size_t end = raw.size();
  while (begin < end && std::isspace(static_cast<unsigned char>(raw[begin]))) {
    begin += 1;
  }
  while (end > begin && std::isspace(static_cast<unsigned char>(raw[end - 1]))) {
    end -= 1;
  }
  return raw.substr(begin, end - begin);
}

bool engine::tokenize(const string& raw, string& command,
                      map<string, string>& options) {
  const string text = trimText(raw);
  if (text.empty()) {
    return false;
  }
  size_t pos = 0;
  while (pos < text.size() && !std::isspace(static_cast<unsigned char>(text[pos]))) {
    pos += 1;
  }
  command = text.substr(0, pos);
  for (char& ch : command) {
    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
  }
  while (pos < text.size()) {
    while (pos < text.size() && std::isspace(static_cast<unsigned char>(text[pos]))) {
      pos += 1;
    }
    if (pos >= text.size()) {
      break;
    }
    const size_t start = pos;
    while (pos < text.size() && !std::isspace(static_cast<unsigned char>(text[pos]))) {
      pos += 1;
    }
    const string piece = text.substr(start, pos - start);
    const size_t eq = piece.find('=');
    if (eq == string::npos) {
      throw InputError("SYNTAX");
    }
    const string key = piece.substr(0, eq);
    const string value = piece.substr(eq + 1);
    if (key.empty() || value.empty() || options.count(key) != 0) {
      throw InputError("SYNTAX");
    }
    options[key] = value;
  }
  return true;
}

void engine::requireKeys(const map<string, string>& options,
                         const vector<string>& required,
                         const vector<string>& allowed) {
  for (const auto& entry : options) {
    if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      throw InputError("SYNTAX");
    }
  }
  for (const string& key : required) {
    if (options.count(key) == 0) {
      throw InputError("ARG");
    }
  }
}

i64 engine::parseUint(const string& text, i64 low, i64 high, const string& name) {
  if (text.empty()) {
    throw InputError("ARG");
  }
  i64 value = 0;
  for (char ch : text) {
    if (ch < '0' || ch > '9') {
      throw InputError("ARG");
    }
    value = value * 10 + (ch - '0');
    if (value > high) {
      throw InputError("ARG");
    }
  }
  if (value < low) {
    throw InputError("ARG");
  }
  static_cast<void>(name);
  return value;
}

Coord engine::parseCoord(const string& text) {
  const size_t colon = text.find(':');
  if (colon == string::npos || text.find(':', colon + 1) != string::npos) {
    throw InputError("ARG");
  }
  Coord pos;
  pos.x = static_cast<int>(parseUint(text.substr(0, colon), 0, 11, "x"));
  pos.y = static_cast<int>(parseUint(text.substr(colon + 1), 0, 11, "y"));
  return pos;
}

vector<Coord> engine::parseCoordList(const string& text) {
  if (text.empty()) {
    return {};
  }
  vector<Coord> result;
  size_t start = 0;
  while (true) {
    const size_t comma = text.find(',', start);
    const string atom = text.substr(start, comma == string::npos ? string::npos : comma - start);
    if (atom.empty()) {
      throw InputError("ARG");
    }
    result.push_back(parseCoord(atom));
    if (comma == string::npos) {
      break;
    }
    start = comma + 1;
  }
  return result;
}

string engine::coordText(Coord p) {
  return std::to_string(p.x) + ":" + std::to_string(p.y);
}

Cell engine::cellOf(Coord p) {
  return Cell(p.x, p.y);
}
