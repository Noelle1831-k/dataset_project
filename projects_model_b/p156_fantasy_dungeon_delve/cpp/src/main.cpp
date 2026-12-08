#include "common.hpp"

namespace {
using engine::Engine;
using std::cout;
using std::string;
using std::vector;

void emit(const vector<string> &lines) {
  for (const string &line : lines) {
    cout << line << '\n';
  }
}
}  // namespace

int main() {
  Engine program;
  string raw;
  while (std::getline(std::cin, raw)) {
    vector<string> tokens = engine::lex_split(raw);
    if (tokens.empty()) {
      continue;
    }
    string command = engine::lex_command(tokens);
    if (command == "EXIT" || command == "QUIT") {
      break;
    }
    vector<string> lines = engine::ops_dispatch(program, command, tokens);
    if (lines.empty()) {
      emit({"ERR UNKNOWN_CMD"});
      continue;
    }
    emit(lines);
  }
  return 0;
}
