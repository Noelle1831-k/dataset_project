"use strict";

function eligibleRivals(rivals, car, minimum) {
  const selected = [];
  for (const rival of Object.values(rivals)) {
    if (rival.runs < 1 || rival.total < minimum) continue;
    if (car !== null && rival.car !== car) continue;
    selected.push(rival);
  }
  return selected;
}

function compareRank(left, right) {
  if (left.total !== right.total) return right.total - left.total;
  if (left.best !== right.best) return right.best - left.best;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function leaderboard(rivals, top = 10, car = null, minimum = 0) {
  const selected = eligibleRivals(rivals, car, minimum);
  selected.sort(compareRank);
  return { rows: selected.slice(0, top), eligible: selected.length };
}

function bestScore(rivals, car = null) {
  const selected = eligibleRivals(rivals, car, 0);
  if (selected.length === 0) return 0;
  return Math.max(...selected.map((rival) => rival.total));
}

module.exports = { eligibleRivals, compareRank, leaderboard, bestScore };
