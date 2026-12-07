#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(State& state, History& history,
                                  const std::vector<std::string>& parts) {
  std::vector<std::string> lines;
  std::string cmd = parts[0];
  std::vector<std::string> args(parts.begin() + 1, parts.end());
  if (cmd == "INIT") {
    history_clear(history);
    return cmd_init(state, args);
  }
  if (cmd == "DEPLOY" || cmd == "UPGRADE" || cmd == "RETIRE" || cmd == "STEP") {
    history_push(history, state);
    if (cmd == "DEPLOY") {
      lines = cmd_deploy(state, args);
    } else if (cmd == "UPGRADE") {
      lines = cmd_upgrade(state, args);
    } else if (cmd == "RETIRE") {
      lines = cmd_retire(state, args);
    } else {
      lines = cmd_step(state, args);
    }
    if (!lines.empty() && lines[0].compare(0, 4, "ERR ") == 0) {
      history_rollback(history, state);
    }
    return lines;
  }
  if (cmd == "QUERY") {
    return query_lines(state, args);
  }
  if (cmd == "STATS") {
    if (!args.empty()) {
      lines.push_back("ERR SYNTAX");
      return lines;
    }
    return stats_lines(state);
  }
  if (cmd == "UNDO") {
    if (!args.empty()) {
      lines.push_back("ERR SYNTAX");
      return lines;
    }
    if (!state.inited) {
      lines.push_back("ERR NO_INIT");
      return lines;
    }
    if (!history_rollback(history, state)) {
      lines.push_back("ERR NO_HISTORY");
      return lines;
    }
    char buf[96];
    snprintf(buf, sizeof(buf), "ROLLBACK DEPTH=%d TICK=%d", history_depth(history), state.tick);
    lines.push_back(std::string(buf));
    return lines;
  }
  if (cmd == "TOP") {
    if (!state.inited) {
      lines.push_back("ERR NO_INIT");
      return lines;
    }
    if (args.size() != 1) {
      lines.push_back("ERR SYNTAX");
      return lines;
    }
    int k = 0;
    if (!parse_integer(args[0], k)) {
      lines.push_back("ERR ARG");
      return lines;
    }
    if (k < 1 || k > static_cast<int>(state.units.size())) {
      lines.push_back("ERR ARG");
      return lines;
    }
    return top_lines(state, k);
  }
  lines.push_back("ERR UNKNOWN_CMD");
  return lines;
}

int main(void) {
  State state = make_state();
  History history;
  std::string line;
  while (std::getline(std::cin, line)) {
    if (!line.empty() && line[line.size() - 1] == '\r') {
      line.erase(line.size() - 1);
    }
    std::vector<std::string> parts = tokenize(line);
    if (parts.empty()) {
      continue;
    }
    if (parts[0] == "QUIT") {
      if (parts.size() != 1) {
        std::cout << "ERR SYNTAX\n";
        continue;
      }
      if (state.inited) {
        std::cout << "BYE TICK=" << state.tick << "\n";
      } else {
        std::cout << "BYE\n";
      }
      return 0;
    }
    std::vector<std::string> lines = dispatch(state, history, parts);
    for (size_t i = 0; i < lines.size(); i += 1) {
      std::cout << lines[i] << "\n";
    }
  }
  return 0;
}
