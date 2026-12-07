#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
CommandResult dispatch(Registry& registry, Operations& operations,
                       const vector<string>& tokens) {
  const string& command = tokens[0];
  const vector<string> args(tokens.begin() + 1, tokens.end());
  if (command == "REGISTER") return operations.registerWarlord(args);
  if (command == "RECRUIT") return operations.recruit(args);
  if (command == "UPGRADE") return operations.upgrade(args);
  if (command == "MARCH") return operations.march(args);
  if (command == "ROLLBACK") return operations.rollback(args);
  if (command == "FILTER") {
    if (args.size() != 2) {
      return {Status::BadArg, {}, false};
    }
    Terrain terrain;
    if (!parseTerrain(args[0], terrain)) {
      return {Status::BadTerrain, {}, false};
    }
    i64 minimum = 0;
    if (!parseInteger(args[1], minimum)) {
      return {Status::BadArg, {}, false};
    }
    if (!inRange(minimum, 0, 100000000)) {
      return {Status::BadRange, {}, false};
    }
    return {Status::Ok, renderFilter(
        filterEntries(registry, terrain, minimum)), false};
  }
  if (command == "LEADERBOARD") {
    if (args.size() != 1) {
      return {Status::BadArg, {}, false};
    }
    i64 limit = 0;
    if (!parseInteger(args[0], limit)) {
      return {Status::BadArg, {}, false};
    }
    if (!inRange(limit, 1, 10)) {
      return {Status::BadRange, {}, false};
    }
    const int count = static_cast<int>(limit);
    const vector<Warlord> rows = leaderboardEntries(registry, count);
    return {Status::Ok, renderLeaderboard(rows, registry.active()), false};
  }
  return {Status::Unknown, {}, false};
}

void outputResult(const CommandResult& result) {
  if (result.status != Status::Ok) {
    cout << "ERR " << statusName(result.status) << "\n";
    return;
  }
  for (const string& line : result.lines) {
    cout << line << "\n";
  }
}
}  // namespace

int main() {
  Registry registry;
  Journal journal;
  Operations operations(registry, journal);
  string source;
  while (getline(cin, source)) {
    const vector<string> tokens = tokenize(source);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
      break;
    }
    const CommandResult result = dispatch(registry, operations, tokens);
    outputResult(result);
    if (result.stop) {
      break;
    }
  }
  return 0;
}
