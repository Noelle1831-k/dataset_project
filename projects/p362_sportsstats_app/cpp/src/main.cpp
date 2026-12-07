#include "app.hpp"

#include <iostream>

static int dispatch(Store &state, History &hist,
                    const std::vector<std::string> &fields,
                    std::vector<std::string> &result) {
  const std::string &cmd = fields[0];
  if (cmd == "INIT") {
    if (fields.size() != 1) {
      result = {"ERR ARG"};
      return 0;
    }
    state.players.clear();
    hist.stack.clear();
    result = {"OK INIT"};
    return 0;
  }
  if (cmd == "ADD") {
    result = cmd_add(state, hist, fields);
    return 0;
  }
  if (cmd == "RECORD") {
    result = cmd_record(state, hist, fields);
    return 0;
  }
  if (cmd == "DEL") {
    result = cmd_del(state, hist, fields);
    return 0;
  }
  if (cmd == "UNDO") {
    if (fields.size() != 1) {
      result = {"ERR ARG"};
      return 0;
    }
    std::string action = undo_snapshot(hist, state);
    if (action.empty()) {
      result = {"ERR NO_UNDO"};
      return 0;
    }
    result = {"OK UNDO " + action};
    return 0;
  }
  if (cmd == "SHOW") {
    result = cmd_show(state, fields);
    return 0;
  }
  if (cmd == "LIST") {
    result = cmd_list(state, fields);
    return 0;
  }
  if (cmd == "RANK") {
    result = cmd_rank(state, fields);
    return 0;
  }
  if (cmd == "STATS") {
    result = cmd_stats(state, fields);
    return 0;
  }
  if (cmd == "QUIT") {
    return 1;
  }
  result = {"ERR CMD"};
  return 0;
}

int main(void) {
  Store state = new_store();
  History hist = new_history();
  std::string line;
  std::vector<std::string> out;
  bool quit = false;
  while (std::getline(std::cin, line)) {
    std::vector<std::string> fields = split_fields(line);
    if (fields.empty()) {
      continue;
    }
    std::vector<std::string> result;
    int code = dispatch(state, hist, fields, result);
    if (code == 1) {
      out.push_back("OK QUIT");
      quit = true;
    } else {
      for (std::size_t i = 0; i < result.size(); ++i) {
        out.push_back(result[i]);
      }
    }
    if (quit) {
      break;
    }
  }
  for (std::size_t i = 0; i < out.size(); ++i) {
    std::cout << out[i] << "\n";
  }
  return 0;
}
