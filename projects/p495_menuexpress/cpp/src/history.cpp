#include "app.hpp"

using namespace std;

void pushHistory(State &st, History &hist) {
  while ((int)hist.size() >= UNDO_DEPTH) {
    hist.erase(hist.begin());
  }
  hist.push_back(st);
}

int undoState(State &st, History &hist) {
  if (hist.empty()) {
    return -1;
  }
  st = hist.back();
  hist.pop_back();
  return (int)hist.size();
}

string undoCommand(State &st, History &hist, const vector<string> &args) {
  if (args.size() != 0) {
    return "ERR ARGS";
  }
  int left = undoState(st, hist);
  if (left < 0) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + to_string(left);
}
