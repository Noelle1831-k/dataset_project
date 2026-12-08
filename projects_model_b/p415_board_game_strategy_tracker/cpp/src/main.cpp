#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
  ios::sync_with_stdio(false);
  ops::Registry registry;
  ops::Journal journal;
  string line;
  while (getline(cin, line)) {
    if (line.find_first_not_of(" \t\r") == string::npos) continue;
    Tokens tokens = lex::tokenize(line);
    if (tokens.words.empty()) continue;
    string command = tokens.words[0];
    vector<string> args(tokens.words.begin() + 1, tokens.words.end());
    if (command == "QUIT" || command == "EXIT") return 0;
    vector<string> lines;
    try {
      if (command == "INIT") lines = ops::init(registry, journal, args);
      else if (command == "MOVE") lines = ops::move(registry, journal, args);
      else if (command == "UNDO") lines = ops::undo(registry, journal, args);
      else if (command == "EVAL") lines = ops::eval(registry, args);
      else if (command == "FILTER") lines = ops::filter(registry, args);
      else if (command == "REPORT") lines = ops::report(registry, args);
      else throw CliError("CMD");
    } catch (const CliError &error) {
      lines = {"ERR " + error.code};
    }
    for (const string &output : lines) cout << output << '\n';
  }
  return 0;
}
