#include "common.hpp"
using namespace std;
using namespace engine;
static vector<string> handle_filter(Operations& ops, const vector<string>& args) {
  if (args.size() != 3) return {"ERR SYNTAX"};
  string symptom; i64 low = 0, high = 0;
  if (!parse_word(args[0], symptom) || !parse_int(args[1], MIN_SEVERITY, MAX_SEVERITY, low) ||
      !parse_int(args[2], MIN_SEVERITY, MAX_SEVERITY, high) || low > high) return {"ERR ARG"};
  return filter_records(ops.registry.all(), symptom, low, high);
}
static vector<string> handle_leaderboard(Operations& ops, const vector<string>& args) {
  if (args.size() != 1) return {"ERR SYNTAX"};
  i64 top_k = 0;
  if (!parse_int(args[0], 1, LEADERBOARD_MAX, top_k)) return {"ERR ARG"};
  return leaderboard(ops.registry.all(), top_k);
}
static vector<string> handle_report(Operations& ops, const vector<string>& args) {
  if (args.size() != 1) return {"ERR SYNTAX"};
  string upper = args[0];
  for (char& ch : upper) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  if (upper == "ALL") return {format_report("ALL", ops.registry.all())};
  string symptom;
  if (!parse_word(args[0], symptom)) return {"ERR ARG"};
  return {format_report(symptom, ops.registry.by_symptom(symptom))};
}
int main() {
  Registry registry;
  Journal journal;
  Operations ops(registry, journal);
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) continue;
    string command;
    vector<string> args(tokens.begin() + 1, tokens.end());
    vector<string> out;
    if (!parse_command(tokens[0], command)) out = {"ERR SYNTAX"};
    else if (command == "EXIT" || command == "QUIT") break;
    else if (command == "LOG") out = ops.log(args);
    else if (command == "UPDATE") out = ops.update(args);
    else if (command == "REMOVE") out = ops.remove(args);
    else if (command == "INSPECT") out = ops.inspect(args);
    else if (command == "ROLLBACK") out = ops.rollback(args);
    else if (command == "FILTER") out = handle_filter(ops, args);
    else if (command == "LEADERBOARD") out = handle_leaderboard(ops, args);
    else if (command == "REPORT") out = handle_report(ops, args);
    else out = {"ERR SYNTAX"};
    for (const string& text : out) cout << text << '\n';
  }
  return 0;
}
