#include "common.hpp"
#include <iostream>
#include <sstream>

using namespace std;
using namespace engine;

vector<string> engine::op_inspect(Registry &registry, const vector<string> &tokens) {
  require_args(tokens, 1);
  string upper = tokens[0];
  for (char &ch : upper) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  if (upper == "ALL") {
    vector<string> lines;
    for (const Kingdom &kingdom : registry.all()) lines.push_back(format_state(kingdom));
    lines.push_back("END INSPECT count=" + to_string(registry.size()));
    return lines;
  }
  const Kingdom *kingdom = registry.lookup(parse_name(tokens[0]));
  if (kingdom == nullptr) throw ArgError("NOT_FOUND");
  return {format_state(*kingdom)};
}

vector<string> engine::op_report(Registry &registry, JournalLog &journal, const vector<string> &tokens) {
  if (tokens.empty()) throw ArgError("ARG_COUNT");
  string mode = tokens[0];
  for (char &ch : mode) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  vector<string> tail(tokens.begin() + 1, tokens.end());
  if (mode == "SUMMARY") {
    require_args(tail, 0);
    return {format_summary(registry, journal)};
  }
  if (mode == "LEADERBOARD") {
    require_args(tail, 1);
    return leaderboard_lines(registry.all(), parse_int(tail[0], 1, MAX_RANK));
  }
  if (mode == "FILTER") return filter_lines(registry.all(), tail);
  throw ArgError("SYNTAX");
}

static pair<vector<string>, bool> route(const vector<string> &tokens, Registry &registry,
                                        JournalLog &journal) {
  string command = tokens[0];
  for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  vector<string> args(tokens.begin() + 1, tokens.end());
  if (command == "EXIT" || command == "QUIT") {
    require_args(args, 0);
    return {{}, true};
  }
  if (command == "INIT") return {op_init(registry, journal, args), false};
  if (command == "BUILD") return {op_build(registry, journal, args), false};
  if (command == "RECRUIT") return {op_recruit(registry, journal, args), false};
  if (command == "RAID") return {op_raid(registry, journal, args), false};
  if (command == "ROLLBACK") return {op_rollback(registry, journal, args), false};
  if (command == "INSPECT") return {op_inspect(registry, args), false};
  if (command == "REPORT") return {op_report(registry, journal, args), false};
  throw ArgError("CMD");
}

int engine::run_cli(istream &input, ostream &output) {
  Registry registry;
  JournalLog journal;
  string raw;
  while (getline(input, raw)) {
    vector<string> tokens = tokenize(raw);
    if (tokens.empty()) continue;
    try {
      pair<vector<string>, bool> result = route(tokens, registry, journal);
      for (const string &line : result.first) output << line << '\n';
      if (result.second) break;
    } catch (const ArgError &error) {
      output << "ERR " << error.code() << '\n';
    } catch (const exception &) {
      output << "ERR INTERNAL\n";
    }
  }
  return 0;
}

int main() {
  return engine::run_cli(cin, cout);
}
