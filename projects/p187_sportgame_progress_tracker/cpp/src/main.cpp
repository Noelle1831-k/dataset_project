#include "app.hpp"

#include <iostream>

static std::vector<std::string> dispatch(Tracker &tracker,
                                         const std::vector<std::string> &tokens) {
  std::string name = tokens[0];
  std::vector<std::string> out;
  if (name == "INIT") {
    expectArity(tokens, 1);
    out.push_back(resetAll(tracker));
  } else if (name == "ADD") {
    expectArity(tokens, 7);
    out.push_back(addEntry(tracker, tokens));
  } else if (name == "UPD") {
    expectArity(tokens, 5);
    out.push_back(updateEntry(tracker, tokens));
  } else if (name == "DEL") {
    expectArity(tokens, 2);
    out.push_back(deleteEntry(tracker, tokens));
  } else if (name == "UNDO") {
    expectArity(tokens, 1);
    out.push_back(undoLast(tracker));
  } else if (name == "RANK") {
    if (tokens.size() != 3 && tokens.size() != 4) {
      throw CommandError("ERR SYNTAX");
    }
    out = rankCommand(tracker, tokens);
  } else if (name == "STATS") {
    expectArity(tokens, 2);
    out.push_back(statsCommand(tracker, tokens));
  } else {
    throw CommandError("ERR UNKNOWN");
  }
  return out;
}

static std::string trimLine(const std::string &raw) {
  std::size_t first = raw.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) {
    return "";
  }
  std::size_t last = raw.find_last_not_of(" \t\r\n");
  return raw.substr(first, last - first + 1);
}

int main(void) {
  std::ios::sync_with_stdio(false);
  Tracker tracker = newTracker();
  std::string raw;
  while (std::getline(std::cin, raw)) {
    std::string line = trimLine(raw);
    if (line.empty()) {
      continue;
    }
    std::vector<std::string> tokens = splitTokens(line);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "QUIT") {
      break;
    }
    try {
      std::vector<std::string> out = dispatch(tracker, tokens);
      for (std::size_t idx = 0; idx < out.size(); ++idx) {
        std::cout << out[idx] << "\n";
      }
    } catch (const CommandError &err) {
      std::cout << err.code << "\n";
    } catch (const std::exception &err) {
      std::cout << "ERR ARG\n";
    }
  }
  return 0;
}
