#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

int main() {
  OperationEngine engine;
  string line;
  while (getline(cin, line)) {
    string command;
    vector<Field> fields;
    if (lex_split(line, command, fields) != Status::Ok) {
      cout << lex_error(Status::Syntax) << '\n';
      continue;
    }
    if (command.empty()) {
      continue;
    }
    if (command == "EXIT" || command == "QUIT") {
      if (!fields.empty()) {
        cout << lex_error(Status::BadArg) << '\n';
        continue;
      }
      break;
    }
    Reply reply = engine.handle(command, fields);
    for (const string& rendered : reply.lines) {
      cout << rendered << '\n';
    }
  }
  return 0;
}
