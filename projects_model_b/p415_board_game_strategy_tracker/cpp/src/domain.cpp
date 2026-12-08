#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine::dom {
string archName(Archetype value) {
  switch (value) {
    case Archetype::Rush: return "RUSH";
    case Archetype::Control: return "CONTROL";
    case Archetype::Econ: return "ECON";
    default: return "HYBRID";
  }
}

Strategy create(const string &ident, Archetype archetype, i64 risk, i64 focus) {
  Strategy strategy;
  strategy.ident = ident;
  strategy.archetype = archetype;
  strategy.risk = risk;
  strategy.focus = focus;
  return strategy;
}

void applyMove(Strategy &strategy, Action action, i64 tile, i64 value) {
  i64 points = value;
  i64 riskDelta = 0;
  i64 focusDelta = 0;
  if (action == Action::Claim) {
    points += tile / 8; riskDelta = -1; focusDelta = 1;
  } else if (action == Action::Build) {
    points += 2 * value + 5; riskDelta = -2; focusDelta = 2;
  } else if (action == Action::Strike) {
    points += 3 * value + tile % 6 + 5; riskDelta = 3; focusDelta = -1;
  } else {
    points += strategy.focus / 4 + strategy.risk / 5 + 4; riskDelta = -1; focusDelta = 1;
  }
  bool bonus = false;
  i64 extra = 0;
  if (strategy.archetype == Archetype::Rush && action == Action::Strike) { bonus = true; extra = 5; }
  if (strategy.archetype == Archetype::Control && action == Action::Adapt) { bonus = true; extra = 3; }
  if (strategy.archetype == Archetype::Econ && action == Action::Build) { bonus = true; extra = 4; }
  if (strategy.archetype == Archetype::Hybrid) { bonus = true; extra = 2; }
  if (bonus) points += extra;
  strategy.score += points;
  strategy.risk = clamp(strategy.risk + riskDelta, static_cast<i64>(0), static_cast<i64>(100));
  strategy.focus = clamp(strategy.focus + focusDelta, static_cast<i64>(0), static_cast<i64>(100));
  strategy.moves += 1;
}

Snapshot snapshot(const Strategy &strategy) {
  Snapshot snap;
  snap.score = strategy.score;
  snap.risk = strategy.risk;
  snap.focus = strategy.focus;
  snap.moves = strategy.moves;
  return snap;
}

void restore(Strategy &strategy, const Snapshot &snap) {
  strategy.score = snap.score;
  strategy.risk = snap.risk;
  strategy.focus = snap.focus;
  strategy.moves = snap.moves;
}

string grade(i64 score) {
  if (score >= 120) return "S";
  if (score >= 80) return "A";
  if (score >= 40) return "B";
  if (score >= 10) return "C";
  return "D";
}
}
