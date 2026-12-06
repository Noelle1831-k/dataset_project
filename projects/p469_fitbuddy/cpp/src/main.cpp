#include "app.hpp"

#include <iostream>

namespace fb {

std::vector<std::string> dispatch(Store &st, const std::vector<std::string> &t) {
  const std::string &cmd = t[0];
  if (cmd == "ADDEX") {
    return cmdAddEx(st, t);
  }
  if (cmd == "UPDEX") {
    return cmdUpdEx(st, t);
  }
  if (cmd == "DELEX") {
    return cmdDelEx(st, t);
  }
  if (cmd == "SETGOAL") {
    return cmdSetGoal(st, t);
  }
  if (cmd == "LOG") {
    return cmdLog(st, t);
  }
  if (cmd == "PLAN") {
    return cmdPlan(st, t);
  }
  if (cmd == "RANK") {
    return cmdRank(st, t);
  }
  if (cmd == "LIST") {
    return cmdList(st, t);
  }
  if (cmd == "STATS") {
    return cmdStats(st, t);
  }
  if (cmd == "UNDO") {
    return cmdUndo(st, t);
  }
  std::vector<std::string> out;
  out.push_back("ERR CMD");
  return out;
}

}  // namespace fb

int main(void) {
  fb::Store st;
  fb::initStore(st);
  std::string line;
  while (std::getline(std::cin, line)) {
    std::vector<std::string> tokens = fb::tokenize(line);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "QUIT") {
      break;
    }
    std::vector<std::string> rows = fb::dispatch(st, tokens);
    for (size_t i = 0; i < rows.size(); ++i) {
      std::cout << rows[i] << "\n";
    }
  }
  return 0;
}
