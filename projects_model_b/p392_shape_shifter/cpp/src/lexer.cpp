#include "common.hpp"

using namespace std;
using namespace engine;

LexedLine engine::split_line(const string &line) {
  LexedLine result;
  istringstream stream(line);
  string token;
  if (!(stream >> result.command)) return result;
  for (char &ch : result.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  while (stream >> token) result.tokens.push_back(token);
  return result;
}

map<string, string> engine::parse_pairs(const vector<string> &tokens) {
  map<string, string> pairs;
  for (const string &token : tokens) {
    size_t at = token.find('=');
    if (at == string::npos || at == 0 || at + 1 == token.size()) throw ProtocolError("ARG");
    string key = token.substr(0, at);
    string value = token.substr(at + 1);
    for (char ch : key) {
      if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') throw ProtocolError("ARG");
    }
    for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (pairs.find(key) != pairs.end()) throw ProtocolError("ARG");
    pairs[key] = value;
  }
  return pairs;
}

void engine::check_keys(const map<string, string> &pairs,
                        const vector<string> &required, const vector<string> &optional) {
  vector<string> allowed = required;
  allowed.insert(allowed.end(), optional.begin(), optional.end());
  for (const auto &entry : pairs) {
    if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      throw ProtocolError("ARG");
    }
  }
  for (const string &key : required) {
    if (pairs.find(key) == pairs.end()) throw ProtocolError("ARG");
  }
}

int engine::parse_int(const string &raw, int low, int high) {
  if (raw.empty() || raw == "-") throw ProtocolError("ARG");
  size_t start = raw[0] == '-' ? 1 : 0;
  if (start == raw.size()) throw ProtocolError("ARG");
  for (size_t i = start; i < raw.size(); ++i) {
    if (!isdigit(static_cast<unsigned char>(raw[i]))) throw ProtocolError("ARG");
  }
  i64 value = 0;
  for (size_t i = start; i < raw.size(); ++i) {
    value = value * 10 + (raw[i] - '0');
    if (value > 1000000000LL) throw ProtocolError("ARG");
  }
  if (raw[0] == '-') value = -value;
  if (value < low || value > high) throw ProtocolError("ARG");
  return static_cast<int>(value);
}

string engine::parse_shape(const string &raw) {
  string name = raw;
  for (char &ch : name) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  if (name == "S" || name == "SQUARE") return "SQUARE";
  if (name == "T" || name == "TRIANGLE") return "TRIANGLE";
  if (name == "C" || name == "CIRCLE") return "CIRCLE";
  throw ProtocolError("SHAPE");
}

vector<Cell> engine::decode_pattern(const string &raw, int rows, int cols) {
  vector<string> parts;
  size_t start = 0;
  while (true) {
    size_t comma = raw.find(',', start);
    if (comma == string::npos) {
      parts.push_back(raw.substr(start));
      break;
    }
    parts.push_back(raw.substr(start, comma - start));
    start = comma + 1;
  }
  if (static_cast<int>(parts.size()) != rows * cols) throw ProtocolError("ARG");
  vector<Cell> cells;
  for (const string &part : parts) {
    if (part == ".") {
      cells.push_back({"", 0, true});
      continue;
    }
    if (part.size() != 2 || part[1] < '0' || part[1] > '3') throw ProtocolError("PATTERN");
    string shape;
    if (part[0] == 'S' || part[0] == 's') shape = "SQUARE";
    else if (part[0] == 'T' || part[0] == 't') shape = "TRIANGLE";
    else if (part[0] == 'C' || part[0] == 'c') shape = "CIRCLE";
    else throw ProtocolError("PATTERN");
    cells.push_back({shape, part[1] - '0', false});
  }
  return cells;
}
