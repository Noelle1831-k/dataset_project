#include "app.hpp"

#include <iostream>

using namespace std;

string dispatch(State &st, History &hist, const string &cmd,
                const vector<string> &args) {
  if (cmd == "ADD_RESTAURANT") {
    return addRestaurant(st, hist, args);
  }
  if (cmd == "ADD_DISH") {
    return addDish(st, hist, args);
  }
  if (cmd == "MENU_ADD") {
    return menuAdd(st, hist, args);
  }
  if (cmd == "MENU_DROP") {
    return menuDrop(st, hist, args);
  }
  if (cmd == "MENU_SHOW") {
    return menuShowCommand(st, hist, args);
  }
  if (cmd == "SCHEDULE") {
    return schedule(st, hist, args);
  }
  if (cmd == "RANK") {
    return rankCommand(st, hist, args);
  }
  if (cmd == "STATS") {
    return statsCommand(st, hist, args);
  }
  if (cmd == "UNDO") {
    return undoCommand(st, hist, args);
  }
  return "ERR UNKNOWN_CMD";
}

int main() {
  State st;
  History hist;
  string line = "";
  while (getline(cin, line)) {
    vector<string> tokens = splitTokens(line);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "QUIT") {
      break;
    }
    vector<string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
      args.push_back(tokens[i]);
    }
    cout << dispatch(st, hist, tokens[0], args) << "\n";
  }
  return 0;
}
