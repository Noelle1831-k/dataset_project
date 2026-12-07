#include "common.hpp"
#include <iostream>

using namespace std;
using namespace engine;

namespace {

void emitError(Status status) {
  cout << "ERR " << statusName(status) << '\n';
}

vector<string> handleCommand(OperationEngine& engine, const string& command,
                             const vector<string>& args) {
  if (command == "EXIT" || command == "QUIT") {
    if (!args.empty()) throw CommandError(Status::Arg);
    return {};
  }
  const auto pairs = parsePairs(args);
  if (command == "REGISTER") return engine.registerTeam(pairs);
  if (command == "RECORD") return engine.record(pairs);
  if (command == "UPDATE") return engine.update(pairs);
  if (command == "REMOVE") return engine.remove(pairs);
  if (command == "ROLLBACK") return engine.rollback(pairs);
  if (command == "REPORT") {
    validateKeys(pairs, {}, {"team"});
    auto found = pairs.find("team");
    if (found != pairs.end()) {
      const string teamId = parseIdText(found->second);
      const Team* team = engine.registry.get(teamId);
      if (team == nullptr) throw CommandError(Status::NotFound);
      return {renderTeam(aggregateStats(*team))};
    }
    return renderAll(engine.registry);
  }
  if (command == "RANK") {
    validateKeys(pairs, {"metric"}, {"top", "min_games", "min_possession"});
    string metric = pairs.at("metric");
    for (char& ch : metric) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (metric != "score" && metric != "goals" && metric != "assists" &&
        metric != "shots" && metric != "possession" && metric != "accuracy") {
      throw CommandError(Status::Arg);
    }
    const string topText = pairs.count("top") ? pairs.at("top") : "10";
    const string gamesText = pairs.count("min_games") ? pairs.at("min_games") : "0";
    const string possessionText = pairs.count("min_possession")
                                      ? pairs.at("min_possession") : "0";
    const i64 top = parseInteger(topText, 1, 100);
    const i64 minGames = parseInteger(gamesText, 0, 999);
    const i64 minPossession = parseInteger(possessionText, 0, 100);
    auto rows = rankTeams(engine.registry, metric, top, minGames, minPossession);
    return renderRank(metric, rows);
  }
  throw CommandError(Status::Unknown);
}

}  // namespace

int main() {
  ios::sync_with_stdio(false);
  OperationEngine engine;
  string line;
  while (getline(cin, line)) {
    const ParsedLine parsed = splitCommand(line);
    if (parsed.empty) continue;
    try {
      vector<string> lines = handleCommand(engine, parsed.command, parsed.args);
      for (const string& output : lines) cout << output << '\n';
      if (parsed.command == "EXIT" || parsed.command == "QUIT") break;
    } catch (const CommandError& error) {
      emitError(error.status);
    } catch (const exception&) {
      cout << "ERR INTERNAL\n";
    } catch (...) {
      cout << "ERR INTERNAL\n";
    }
  }
  return 0;
}
