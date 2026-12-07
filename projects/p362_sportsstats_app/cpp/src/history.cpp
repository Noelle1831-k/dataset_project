#include "app.hpp"

History new_history() {
  History hist;
  hist.limit = static_cast<std::size_t>(UNDO_LIMIT);
  return hist;
}

void push_snapshot(History &hist, const Store &state, const std::string &action) {
  Snapshot snap;
  snap.action = action;
  snap.state = state;
  hist.stack.push_back(snap);
  while (hist.stack.size() > hist.limit) {
    hist.stack.erase(hist.stack.begin());
  }
}

std::string undo_snapshot(History &hist, Store &state) {
  if (hist.stack.empty()) {
    return "";
  }
  Snapshot snap = hist.stack.back();
  hist.stack.pop_back();
  state.players = snap.state.players;
  return snap.action;
}
