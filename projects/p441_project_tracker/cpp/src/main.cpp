#include "app.hpp"

#include <iostream>

string dispatch(const vector<string> &toks) {
  const string &cmd = toks[0];
  if (cmd == "ADD") {
    return cmd_add(toks);
  }
  if (cmd == "SET") {
    return cmd_set(toks);
  }
  if (cmd == "ASSIGN") {
    return cmd_assign(toks);
  }
  if (cmd == "LOG") {
    return cmd_log(toks);
  }
  if (cmd == "DEL") {
    return cmd_del(toks);
  }
  if (cmd == "UNDO") {
    return cmd_undo(toks);
  }
  if (cmd == "LIST") {
    return cmd_list(toks);
  }
  if (cmd == "RANK") {
    return cmd_rank(toks);
  }
  if (cmd == "STATS") {
    return cmd_stats(toks);
  }
  return "ERR CMD";
}

void run_engine() {
  string line;
  while (getline(cin, line)) {
    vector<string> toks = split_line(line);
    if (toks.empty()) {
      continue;
    }
    if (toks[0] == "QUIT") {
      break;
    }
    cout << dispatch(toks) << "\n";
  }
}

int main(void) {
  ios::sync_with_stdio(false);
  reset_store();
  reset_history();
  run_engine();
  return 0;
}
