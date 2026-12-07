#include "app.hpp"

void push(History &log, const Store &current) {
  log.snaps.push_back(current);
  if (static_cast<int>(log.snaps.size()) > HISTORY_CAP) {
    log.snaps.erase(log.snaps.begin());
  }
}

int depth(const History &log) {
  return static_cast<int>(log.snaps.size());
}

void restore(Store &current, const Store &snapshot) {
  current = snapshot;
}

std::string op_undo(Store &current, History &log, const std::vector<std::string> &args) {
  if (args.size() != 1) {
    return "ERR SYNTAX";
  }
  int count = 0;
  if (!parse_range(args[0], 1, HISTORY_CAP, count)) {
    return "ERR ARG";
  }
  if (log.snaps.empty()) {
    return "ERR NO_HISTORY";
  }
  int applied = 0;
  while (applied < count && depth(log) > 0) {
    Store snapshot = log.snaps.back();
    log.snaps.pop_back();
    restore(current, snapshot);
    applied += 1;
  }
  return "UNDO " + std::to_string(applied) + " depth=" + std::to_string(depth(log));
}
