#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static string lex_upper(string text) {
  for (char &ch : text) ch = static_cast<char>(toupper(ch));
  return text;
}

ParseResult lex_tokenize(const string &line) {
  ParseResult result;
  size_t first = line.find_first_not_of(" \t\r\n");
  if (first == string::npos) { result.empty = true; return result; }
  size_t last = line.find_last_not_of(" \t\r\n");
  istringstream stream(line.substr(first, last - first + 1));
  string token;
  stream >> result.command.name;
  result.command.name = lex_upper(result.command.name);
  while (stream >> token) {
    if (count(token.begin(), token.end(), '=') != 1) {
      result.error = "ERR SYNTAX_ARGS"; return result;
    }
    size_t cut = token.find('=');
    string key = token.substr(0, cut), value = token.substr(cut + 1);
    if (key.empty() || value.empty()) { result.error = "ERR SYNTAX_ARGS"; return result; }
    for (char &ch : key) ch = static_cast<char>(tolower(ch));
    if (result.command.args.count(key)) {
      result.error = "ERR DUP_KEY key=" + key; return result;
    }
    result.command.args[key] = value;
  }
  result.ok = true;
  return result;
}

string lex_check_keys(const Command &cmd, const vector<string> &allowed) {
  for (const auto &entry : cmd.args) {
    if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end())
      return "ERR UNKNOWN_KEY key=" + entry.first;
  }
  return "";
}

IntResult lex_parse_int(const string &raw, const string &key, i64 low, i64 high) {
  IntResult result;
  i64 sign = 1;
  string body = raw;
  if (!body.empty() && body[0] == '-') { sign = -1; body = body.substr(1); }
  else if (!body.empty() && body[0] == '+') body = body.substr(1);
  if (body.empty() || !all_of(body.begin(), body.end(), [](char ch) { return isdigit(ch); })) {
    result.error = "ERR BAD_ARG key=" + key; return result;
  }
  i64 value = stoll(body) * sign;
  if (value < low || value > high) { result.error = "ERR BAD_ARG key=" + key; return result; }
  result.ok = true; result.value = value;
  return result;
}

ArgResult lex_require(const Command &cmd, const string &key) {
  ArgResult result;
  auto found = cmd.args.find(key);
  if (found == cmd.args.end()) { result.error = "ERR MISSING_ARG key=" + key; return result; }
  result.ok = true; result.value = found->second;
  return result;
}

}
