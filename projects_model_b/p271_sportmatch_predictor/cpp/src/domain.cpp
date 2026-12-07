#include "common.hpp"

namespace engine {
using namespace std;

namespace {

i64 absDiff(i64 left, i64 right) {
  return left >= right ? left - right : right - left;
}

}  // namespace

string statusName(Status status) {
  if (status == Status::Predicted) {
    return "PREDICTED";
  }
  if (status == Status::Resolved) {
    return "RESOLVED";
  }
  return "PENDING";
}

Match buildMatch(const string &mid, const string &sport,
                 const string &home, const string &away) {
  Match match;
  match.mid = mid;
  match.sport = sport;
  match.home = home;
  match.away = away;
  return match;
}

Probability computeProbabilities(const Match &match) {
  const i64 homeStrength = match.formHome * 2 + match.advantage + match.h2h;
  const i64 awayStrength = match.formAway * 2 + (FORM_MAX - match.h2h);
  const i64 total = homeStrength + awayStrength + DRAW_WEIGHT;
  Probability result;
  result.home = (homeStrength * BASIS) / total;
  result.away = (awayStrength * BASIS) / total;
  result.draw = BASIS - result.home - result.away;
  const i64 values[3] = {result.home, result.draw, result.away};
  const string names[3] = {"HOME", "DRAW", "AWAY"};
  result.pick = names[0];
  result.confidence = values[0];
  for (int i = 1; i < 3; ++i) {
    if (values[i] > result.confidence) {
      result.pick = names[i];
      result.confidence = values[i];
    }
  }
  return result;
}

void applyPrediction(Match &match) {
  const Probability result = computeProbabilities(match);
  match.pHome = result.home;
  match.pDraw = result.draw;
  match.pAway = result.away;
  match.pick = result.pick;
  match.confidence = result.confidence;
  match.status = Status::Predicted;
}

string outcomeOf(i64 goalsHome, i64 goalsAway) {
  if (goalsHome > goalsAway) {
    return "HOME";
  }
  if (goalsHome < goalsAway) {
    return "AWAY";
  }
  return "DRAW";
}

i64 scoreAgainst(const Match &match, const string &outcome, i64 &hit) {
  i64 actualHome = 0;
  i64 actualDraw = 0;
  i64 actualAway = 0;
  if (outcome == "HOME") {
    actualHome = BASIS;
  } else if (outcome == "DRAW") {
    actualDraw = BASIS;
  } else {
    actualAway = BASIS;
  }
  const i64 distance = absDiff(match.pHome, actualHome)
      + absDiff(match.pDraw, actualDraw) + absDiff(match.pAway, actualAway);
  hit = match.pick == outcome ? 1 : 0;
  return BASIS - distance / 2;
}

bool isConsistent(const Match &match) {
  if (match.formHome < 0 || match.formHome > FORM_MAX) {
    return false;
  }
  if (match.formAway < 0 || match.formAway > FORM_MAX) {
    return false;
  }
  if (match.advantage < 0 || match.advantage > ADVANTAGE_MAX) {
    return false;
  }
  if (match.h2h < 0 || match.h2h > FORM_MAX) {
    return false;
  }
  if (match.status == Status::Pending) {
    return true;
  }
  return match.pHome + match.pDraw + match.pAway == BASIS;
}

}  // namespace engine
