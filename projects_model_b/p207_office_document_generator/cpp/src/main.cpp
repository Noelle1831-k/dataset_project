#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const char *errCode(Status status) {
  switch (status) {
    case Status::Syntax:
      return "SYNTAX";
    case Status::BadArg:
      return "BAD_ARG";
    case Status::Exists:
      return "EXISTS";
    case Status::NotFound:
      return "NOT_FOUND";
    case Status::Empty:
      return "EMPTY";
    default:
      return "UNKNOWN";
  }
}

}  // namespace

int main() {
  Registry registry;
  Journal journal;
  OperationEngine engine(registry, journal);
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = splitLine(line);
    if (tokens.empty()) {
      continue;
    }
    string command = toUpper(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    Outcome outcome;
    try {
      if (command == "CREATE" || command == "UPDATE" ||
          command == "REMOVE" || command == "ROLLBACK") {
        outcome.lines = engine.dispatch(command, args);
      } else if (command == "FILTER") {
        outcome.lines = applyFilter(registry, args);
      } else if (command == "RANK") {
        outcome.lines = applyRank(registry, args);
      } else if (command == "REPORT") {
        outcome.lines = args.empty() ? applyReport(registry)
                                     : vector<string>{"ERR SYNTAX"};
      } else if (command == "INSPECT") {
        outcome.lines = applyInspect(registry, args);
      } else if (command == "EXIT" || command == "QUIT") {
        outcome.stop = true;
      } else {
        outcome.lines = {"ERR UNKNOWN"};
      }
    } catch (const CliError &failure) {
      outcome.lines = {string("ERR ") + errCode(failure.status)};
    }
    for (const string &output : outcome.lines) {
      cout << output << "\n";
    }
    if (outcome.stop) {
      break;
    }
  }
  return 0;
}
