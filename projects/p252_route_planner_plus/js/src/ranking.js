"use strict";

const { MODES } = require("./parser");

function computeScore(route) {
  const minutes = route.minutes;
  const traffic = route.traffic;
  const effective = minutes + Math.floor((minutes * traffic) / 200);
  let score = effective * 100;
  score += Math.floor(route.dist / 20);
  score += Math.floor(route.cost / 2);
  score += MODES[route.mode];
  return score;
}

function compareRoutes(left, right) {
  const a = computeScore(left);
  const b = computeScore(right);
  if (a !== b) {
    return a < b ? -1 : 1;
  }
  if (left.id === right.id) {
    return 0;
  }
  return left.id < right.id ? -1 : 1;
}

function sortedForRank(routes) {
  const ordered = routes.slice();
  let index = 1;
  while (index < ordered.length) {
    const current = ordered[index];
    let cursor = index - 1;
    while (cursor >= 0 && compareRoutes(ordered[cursor], current) > 0) {
      ordered[cursor + 1] = ordered[cursor];
      cursor -= 1;
    }
    ordered[cursor + 1] = current;
    index += 1;
  }
  return ordered;
}

function topRoutes(store, mode, limit) {
  const candidates = [];
  for (const rid of store.ids()) {
    const route = store.get(rid);
    if (mode === "*" || route.mode === mode) {
      candidates.push(route);
    }
  }
  return sortedForRank(candidates).slice(0, limit);
}

module.exports = { computeScore, compareRoutes, sortedForRank, topRoutes };
