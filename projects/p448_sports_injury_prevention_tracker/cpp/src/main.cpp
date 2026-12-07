#include "app.hpp"

#include <iostream>

using namespace std;

string dispatch(Store &state, History &hist, const vector<string> &tokens) {
  string command = command_of(tokens);
  if (command == "ATHLETE") {
    return create_athlete(state, hist, tokens);
  }
  if (command == "EXERCISE") {
    return create_exercise(state, hist, tokens);
  }
  if (command == "INJURY") {
    return log_injury(state, hist, tokens);
  }
  if (command == "PROGRESS") {
    return update_progress(state, hist, tokens);
  }
  if (command == "ROUTINE") {
    return plan_routine(state, hist, tokens);
  }
  if (command == "STATUS") {
    return status_line(state, tokens);
  }
  if (command == "LIST") {
    return list_athletes(state, tokens);
  }
  if (command == "RANK") {
    return rank_line(state, tokens);
  }
  if (command == "STATS") {
    if (tokens.size() != 1) {
      return "ERR ARG";
    }
    return stats_line(state);
  }
  if (command == "UNDO") {
    if (tokens.size() != 1) {
      return "ERR ARG";
    }
    string undone = undo(state, hist);
    if (undone.empty()) {
      return "ERR NOHIST";
    }
    return "OK UNDO " + undone;
  }
  return "ERR CMD";
}

int main() {
  ios::sync_with_stdio(false);
  Store state;
  History hist;
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
      continue;
    }
    if (command_of(tokens) == "QUIT") {
      if (tokens.size() != 1) {
        cout << "ERR ARG\n";
        continue;
      }
      break;
    }
    cout << dispatch(state, hist, tokens) << "\n";
  }
  return 0;
}
