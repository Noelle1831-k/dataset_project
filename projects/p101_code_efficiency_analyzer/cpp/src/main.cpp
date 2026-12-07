#include "app.hpp"

#include <cctype>
#include <iostream>

namespace eff {

static std::string upperCase(const std::string &text) {
  std::string result = text;
  for (std::size_t i = 0; i < result.size(); ++i) {
    result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
  }
  return result;
}

static void dispatch(const std::vector<std::string> &tokens, Store &store, History &history) {
  std::string command = upperCase(tokens[0]);
  std::vector<std::string> args(tokens.begin() + 1, tokens.end());
  if (command == "ADD") {
    cmdAdd(store, history, args);
  } else if (command == "UPDATE") {
    cmdUpdate(store, history, args);
  } else if (command == "DEL") {
    cmdDel(store, history, args);
  } else if (command == "UNDO") {
    cmdUndo(store, history, args);
  } else if (command == "QUERY") {
    cmdQuery(store, args);
  } else if (command == "RANK") {
    cmdRank(store, args);
  } else if (command == "STATS") {
    cmdStats(store, args);
  } else {
    printf("ERR UNKNOWN\n");
  }
}

}  // namespace eff

int main() {
  using namespace eff;
  Store store;
  History history;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
      continue;
    }
    if (upperCase(tokens[0]) == "QUIT") {
      break;
    }
    dispatch(tokens, store, history);
  }
  return 0;
}
