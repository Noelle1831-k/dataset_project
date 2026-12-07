#include "common.hpp"

namespace engine {
using namespace std;

namespace {

Outcome failure(const string &code) {
  Outcome outcome;
  outcome.ok = false;
  outcome.lines.push_back("ERR " + code);
  return outcome;
}

Outcome success(const string &line) {
  Outcome outcome;
  outcome.ok = true;
  outcome.lines.push_back(line);
  return outcome;
}

}  // namespace

Outcome opRegister(Registry &registry, const vector<string> &args) {
  if (!arityOk(args, 4)) {
    return failure("SYNTAX");
  }
  if (!validId(args[0]) || !validTeam(args[2]) || !validTeam(args[3])) {
    return failure("SYNTAX");
  }
  string sport;
  if (!decodeSport(args[1], sport)) {
    return failure("UNKNOWN_SPORT");
  }
  if (!registry.addMatch(buildMatch(args[0], sport, args[2], args[3]))) {
    return failure("DUPLICATE_ID");
  }
  return success("OK REGISTER " + args[0]);
}

Outcome opFeature(Registry &registry, const vector<string> &args) {
  if (!arityOk(args, 5)) {
    return failure("SYNTAX");
  }
  Match *match = registry.find(args[0]);
  if (match == nullptr) {
    return failure("NOT_FOUND");
  }
  if (match->status == Status::Resolved) {
    return failure("ALREADY_RESOLVED");
  }
  const i64 lows[4] = {0, 0, 0, 0};
  const i64 highs[4] = {FORM_MAX, FORM_MAX, ADVANTAGE_MAX, FORM_MAX};
  i64 values[4] = {0, 0, 0, 0};
  for (size_t i = 0; i < 4; ++i) {
    string code;
    if (!boundedInteger(args[i + 1], lows[i], highs[i], values[i], code)) {
      return failure(code);
    }
  }
  match->formHome = values[0];
  match->formAway = values[1];
  match->advantage = values[2];
  match->h2h = values[3];
  if (match->status != Status::Pending) {
    applyPrediction(*match);
  }
  return success("OK FEATURE " + match->mid);
}

Outcome opPredict(Registry &registry, const vector<string> &args) {
  if (!arityOk(args, 1)) {
    return failure("SYNTAX");
  }
  Match *match = registry.find(args[0]);
  if (match == nullptr) {
    return failure("NOT_FOUND");
  }
  if (match->status == Status::Resolved) {
    return failure("ALREADY_RESOLVED");
  }
  applyPrediction(*match);
  return success(formatPrediction(*match));
}

Outcome opResult(Registry &registry, const vector<string> &args) {
  if (!arityOk(args, 3)) {
    return failure("SYNTAX");
  }
  Match *match = registry.find(args[0]);
  if (match == nullptr) {
    return failure("NOT_FOUND");
  }
  if (match->status == Status::Pending) {
    return failure("NOT_PREDICTED");
  }
  if (match->status == Status::Resolved) {
    return failure("ALREADY_RESOLVED");
  }
  i64 goalsHome = 0;
  i64 goalsAway = 0;
  string code;
  if (!boundedInteger(args[1], 0, 99, goalsHome, code)) {
    return failure(code);
  }
  if (!boundedInteger(args[2], 0, 99, goalsAway, code)) {
    return failure(code);
  }
  match->goalsHome = goalsHome;
  match->goalsAway = goalsAway;
  match->outcome = outcomeOf(goalsHome, goalsAway);
  match->score = scoreAgainst(*match, match->outcome, match->hit);
  match->status = Status::Resolved;
  return success(formatResult(*match));
}

}  // namespace engine
