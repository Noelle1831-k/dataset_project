#include "app.hpp"

namespace ss {

static std::string upperToken(const std::string& token) {
  std::string text = token;
  for (char& ch : text) {
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 'a' + 'A');
    }
  }
  return text;
}

std::string handleLine(const std::vector<std::string>& tokens, Store& store) {
  if (tokens.empty()) {
    return "";
  }
  std::string command = upperToken(tokens[0]);
  std::vector<std::string> args(tokens.begin() + 1, tokens.end());
  if (command == "ADD") {
    return cmdAdd(args, store);
  }
  if (command == "SCAN") {
    return cmdScan(args, store);
  }
  if (command == "INTEGRITY") {
    return cmdIntegrity(args, store);
  }
  if (command == "SET") {
    return cmdSet(args, store);
  }
  if (command == "DEL") {
    return cmdDel(args, store);
  }
  if (command == "UNDO") {
    return cmdUndo(args, store);
  }
  if (command == "SHOW") {
    return cmdShow(args, store);
  }
  if (command == "LIST") {
    return cmdList(args, store);
  }
  if (command == "RANK") {
    return cmdRank(args, store);
  }
  if (command == "STATS") {
    return cmdStats(args, store);
  }
  if (command == "HIST") {
    if (!args.empty()) {
      return "ERR SYNTAX";
    }
    return "HIST " + std::to_string(historyDepth(store));
  }
  return "ERR SYNTAX";
}

int runLoop(std::istream& input, std::ostream& output) {
  Store store;
  store.threshold = 60;
  store.alerts = 0;
  std::string line;
  while (std::getline(input, line)) {
    std::vector<std::string> tokens = splitTokens(line);
    if (tokens.empty()) {
      continue;
    }
    if (upperToken(tokens[0]) == "QUIT") {
      return 0;
    }
    output << handleLine(tokens, store) << "\n";
  }
  return 0;
}

}  // namespace ss

int main() {
  std::ios::sync_with_stdio(false);
  return ss::runLoop(std::cin, std::cout);
}
