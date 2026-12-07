#include "common.hpp"
#include <iostream>

using namespace std;
using namespace engine;

static bool blank_line(const string &line) {
  for (char ch : line) {
    if (!isspace(static_cast<unsigned char>(ch))) {
      return false;
    }
  }
  return true;
}

static bool known_command(const string &command) {
  const vector<string> commands = {"REGISTER", "DUEL", "ACT", "ROLLBACK",
                                   "FILTER", "LEADERBOARD", "REPORT"};
  return find(commands.begin(), commands.end(), command) != commands.end();
}

static vector<string> dispatch(Engine &engine, const string &command,
                               const map<string, string> &pairs) {
  if (command == "REGISTER") return engine.register_cmd(pairs);
  if (command == "DUEL") return engine.duel_cmd(pairs);
  if (command == "ACT") return engine.act_cmd(pairs);
  if (command == "ROLLBACK") return engine.rollback_cmd(pairs);
  if (command == "FILTER") return run_filter(engine.registry, pairs);
  if (command == "LEADERBOARD") return run_board(engine.registry, pairs);
  return run_report(engine.registry, pairs);
}

int main() {
  Engine engine;
  string line;
  while (getline(cin, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (blank_line(line)) {
      continue;
    }
    vector<string> output;
    try {
      vector<string> tokens = split_tokens(line);
      if (tokens.empty()) {
        continue;
      }
      string command = tokens[0];
      for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
      }
      if (command == "EXIT" || command == "QUIT") {
        break;
      }
      if (!known_command(command)) {
        output = {"ERR SYNTAX"};
      } else {
        vector<string> rest(tokens.begin() + 1, tokens.end());
        output = dispatch(engine, command, parse_pairs(rest));
      }
    } catch (const LexError &error) {
      output = {"ERR " + error.code};
    } catch (...) {
      output = {"ERR ARG"};
    }
    for (const string &row : output) {
      cout << row << "\n";
    }
  }
  return 0;
}
