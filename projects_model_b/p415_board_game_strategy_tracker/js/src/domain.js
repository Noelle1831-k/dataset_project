"use strict";
const ARCHETYPES = ["RUSH", "CONTROL", "ECON", "HYBRID"];
const BONUS = { RUSH: ["STRIKE", 5], CONTROL: ["ADAPT", 3],
  ECON: ["BUILD", 4], HYBRID: [null, 2] };

function createStrategy(ident, archetype, risk, focus) {
  return { ident, archetype, risk, focus, score: 0, moves: 0 };
}

function clamp(value) {
  return Math.min(100, Math.max(0, value));
}

function applyMove(strategy, action, tile, value) {
  let points = value;
  let dRisk = 0;
  let dFocus = 0;
  if (action === "CLAIM") {
    points += Math.floor(tile / 8);
    dRisk = -1; dFocus = 1;
  } else if (action === "BUILD") {
    points += 2 * value + 5;
    dRisk = -2; dFocus = 2;
  } else if (action === "STRIKE") {
    points += 3 * value + (tile % 6) + 5;
    dRisk = 3; dFocus = -1;
  } else {
    points += Math.floor(strategy.focus / 4) + Math.floor(strategy.risk / 5) + 4;
    dRisk = -1; dFocus = 1;
  }
  const [bonusAction, bonus] = BONUS[strategy.archetype];
  if (bonusAction === null || bonusAction === action) points += bonus;
  strategy.score += points;
  strategy.risk = clamp(strategy.risk + dRisk);
  strategy.focus = clamp(strategy.focus + dFocus);
  strategy.moves += 1;
}

function snapshot(strategy) {
  return [strategy.score, strategy.risk, strategy.focus, strategy.moves];
}

function restore(strategy, snap) {
  [strategy.score, strategy.risk, strategy.focus, strategy.moves] = snap;
}

function grade(score) {
  if (score >= 120) return "S";
  if (score >= 80) return "A";
  if (score >= 40) return "B";
  if (score >= 10) return "C";
  return "D";
}

module.exports = { ARCHETYPES, createStrategy, applyMove, snapshot, restore, grade };
