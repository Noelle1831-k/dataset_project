#include "app.hpp"

#include <iostream>

static std::string trimLine(const std::string &raw) {
  std::size_t begin = 0;
  std::size_t end = raw.size();
  while (begin < end && (raw[begin] == ' ' || raw[begin] == '\t' || raw[begin] == '\r')) {
    begin += 1;
  }
  while (end > begin && (raw[end - 1] == ' ' || raw[end - 1] == '\t' || raw[end - 1] == '\r')) {
    end -= 1;
  }
  return raw.substr(begin, end - begin);
}

int run(std::istream &input, std::ostream &output) {
  Store store;
  History history;
  std::string raw;
  while (std::getline(input, raw)) {
    std::string line = trimLine(raw);
    if (line.empty()) {
      continue;
    }
    std::vector<std::string> tokens = tokenize(line);
    std::string command = toUpper(tokens[0]);
    if (command == "QUIT" || command == "EOF") {
      break;
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    try {
      std::vector<std::string> produced;
      if (command == "ADD") {
        produced.push_back(addTask(store, history, args));
      } else if (command == "UPDATE") {
        produced.push_back(updateTask(store, history, args));
      } else if (command == "DEL") {
        produced.push_back(deleteTask(store, history, args));
      } else if (command == "QUERY") {
        produced = queryDay(store, args);
      } else if (command == "RANK") {
        produced = rankTop(store, args);
      } else if (command == "PLAN") {
        produced = planDay(store, args);
      } else if (command == "STATS") {
        if (!args.empty()) {
          throw CommandError("E_ARG");
        }
        produced = stats(store);
      } else if (command == "UNDO") {
        long long count = undoCount(args);
        if (history.depth() == 0) {
          throw CommandError("E_UNDO");
        }
        long long applied = history.undo(store, count);
        produced.push_back("U " + std::to_string(applied) + " "
                           + std::to_string(history.depth()));
      } else {
        throw CommandError("E_CMD");
      }
      for (std::size_t i = 0; i < produced.size(); ++i) {
        output << produced[i] << "\n";
      }
    } catch (const CommandError &err) {
      output << "ERR " << err.code << "\n";
    }
  }
  return 0;
}

int main(void) {
  return run(std::cin, std::cout);
}
