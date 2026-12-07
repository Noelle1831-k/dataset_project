#include "common.hpp"

namespace engine {
using namespace std;

namespace {

struct Dispatch {
  Outcome outcome;
  bool stop = false;
};

Outcome simpleFailure(const string &code) {
  Outcome outcome;
  outcome.ok = false;
  outcome.lines.push_back("ERR " + code);
  return outcome;
}

Outcome simpleLines(const vector<string> &lines) {
  Outcome outcome;
  outcome.ok = true;
  outcome.lines = lines;
  return outcome;
}

vector<string> runFilter(const Registry &registry, const vector<string> &args) {
  vector<string> lines;
  if (args.size() != 2) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  string sport;
  if (!decodeSport(args[0], sport)) {
    lines.push_back("ERR UNKNOWN_SPORT");
    return lines;
  }
  i64 minimum = 0;
  string code;
  if (!boundedInteger(args[1], 0, BASIS, minimum, code)) {
    lines.push_back("ERR " + code);
    return lines;
  }
  const vector<const Match *> rows = filterMatches(registry, sport, minimum);
  lines.push_back("FILTER " + sport + " " + to_string(minimum) + " COUNT=" + to_string(rows.size()));
  for (const Match *match : rows) {
    lines.push_back(match->mid + " " + to_string(match->pHome));
  }
  return lines;
}

vector<string> runLeaderboard(const Registry &registry, const vector<string> &args) {
  vector<string> lines;
  if (args.size() != 1) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  i64 limit = 0;
  string code;
  if (!boundedInteger(args[0], 1, 1000, limit, code)) {
    lines.push_back("ERR " + code);
    return lines;
  }
  const vector<const Match *> rows = leaderboard(registry, limit);
  lines.push_back("LEADERBOARD " + to_string(limit));
  for (size_t i = 0; i < rows.size(); ++i) {
    lines.push_back(to_string(i + 1) + " " + rows[i]->mid + " " + to_string(rows[i]->score)
                    + " " + to_string(rows[i]->hit));
  }
  return lines;
}

vector<string> runReport(const Registry &registry, const vector<string> &args) {
  if (args.size() != 1) {
    return {"ERR SYNTAX"};
  }
  const Match *match = registry.find(args[0]);
  if (match == nullptr) {
    return {"ERR NOT_FOUND"};
  }
  return formatReport(*match);
}

vector<string> runRollback(Registry &registry, Journal &journal, const vector<string> &args) {
  if (args.size() != 1) {
    return {"ERR SYNTAX"};
  }
  i64 steps = 0;
  string code;
  if (!boundedInteger(args[0], 1, 1000, steps, code)) {
    return {"ERR " + code};
  }
  i64 restored = 0;
  if (!journal.rollback(registry, steps, restored)) {
    return {"ERR NO_HISTORY"};
  }
  return {"OK ROLLBACK " + to_string(steps) + " RESTORED=" + to_string(restored)};
}

Dispatch dispatch(Registry &registry, Journal &journal, const Tokens &command) {
  Dispatch result;
  const string &verb = command.verb;
  const vector<string> &args = command.args;
  if (verb == "EXIT" || verb == "QUIT") {
    result.stop = true;
    if (!args.empty()) {
      result.outcome = simpleFailure("SYNTAX");
    }
    return result;
  }
  if (verb == "STATS") {
    if (!args.empty()) {
      result.outcome = simpleFailure("SYNTAX");
    } else {
      result.outcome = simpleLines(evaluateMetrics(registry));
    }
    return result;
  }
  if (verb == "FILTER") {
    result.outcome = simpleLines(runFilter(registry, args));
    return result;
  }
  if (verb == "LEADERBOARD") {
    result.outcome = simpleLines(runLeaderboard(registry, args));
    return result;
  }
  if (verb == "REPORT") {
    result.outcome = simpleLines(runReport(registry, args));
    return result;
  }
  if (verb == "ROLLBACK") {
    result.outcome = simpleLines(runRollback(registry, journal, args));
    return result;
  }
  if (verb == "REGISTER") {
    result.outcome = opRegister(registry, args);
  } else if (verb == "FEATURE") {
    result.outcome = opFeature(registry, args);
  } else if (verb == "PREDICT") {
    result.outcome = opPredict(registry, args);
  } else if (verb == "RESULT") {
    result.outcome = opResult(registry, args);
  } else {
    result.outcome = simpleFailure("UNKNOWN_COMMAND");
    return result;
  }
  if (result.outcome.ok) {
    journal.record(registry);
  }
  return result;
}

}  // namespace

}  // namespace engine

int main() {
  using namespace engine;
  ios::sync_with_stdio(false);
  Registry registry;
  Journal journal(registry);
  string line;
  bool stop = false;
  while (!stop && getline(cin, line)) {
    Tokens tokens = tokenizeLine(line);
    if (tokens.verb.empty()) {
      continue;
    }
    Dispatch result = dispatch(registry, journal, tokens);
    for (const string &out : result.outcome.lines) {
      cout << out << "\n";
    }
    stop = result.stop;
  }
  return 0;
}
