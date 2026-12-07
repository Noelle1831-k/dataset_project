#include "common.hpp"
using namespace std;
using namespace engine;
vector<string> engine::tokenize(const string& line) {
  istringstream input(line);
  vector<string> tokens;
  string token;
  while (input >> token) tokens.push_back(token);
  return tokens;
}
bool engine::parse_command(const string& text, string& out) {
  if (text.size() < 1 || text.size() > 12) return false;
  for (char ch : text) if (!isalpha(static_cast<unsigned char>(ch))) return false;
  out = text;
  for (char& ch : out) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  return true;
}
bool engine::parse_id(const string& text, string& out) {
  if (text.size() < 1 || text.size() > 16) return false;
  for (char ch : text) {
    if (!isalnum(static_cast<unsigned char>(ch)) && ch != '-' && ch != '_') return false;
  }
  out = text;
  return true;
}
bool engine::parse_word(const string& text, string& out) {
  if (text.size() < 1 || text.size() > 16) return false;
  for (char ch : text) if (!isalpha(static_cast<unsigned char>(ch))) return false;
  out = text;
  for (char& ch : out) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  return true;
}
bool engine::parse_int(const string& text, i64 low, i64 high, i64& out) {
  if (text.empty()) return false;
  for (char ch : text) if (ch < '0' || ch > '9') return false;
  i64 value = 0;
  for (char ch : text) {
    if (value > (high - (ch - '0')) / 10 && value > high / 10) return false;
    value = value * 10 + (ch - '0');
    if (value > high) return false;
  }
  if (value < low) return false;
  out = value;
  return true;
}
