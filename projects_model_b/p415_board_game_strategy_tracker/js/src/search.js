"use strict";

function matches(strategy, spec) {
  if (spec.archetype !== null && strategy.archetype !== spec.archetype) return false;
  return strategy.score >= spec.min_score;
}

function compareIds(left, right) {
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function compareScores(left, right) {
  if (left.score !== right.score) return right.score - left.score;
  return compareIds(left, right);
}

function applyLimit(rows, limit) {
  if (limit < 1) return [];
  return rows.slice(0, limit);
}

function filterStrategies(strategies, spec) {
  const rows = strategies.filter((strategy) => matches(strategy, spec));
  const comparator = spec.sort === "id" ? compareIds : compareScores;
  rows.sort(comparator);
  return applyLimit(rows, spec.limit);
}

module.exports = { filterStrategies };
