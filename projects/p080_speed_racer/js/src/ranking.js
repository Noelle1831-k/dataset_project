"use strict";

// Deterministic ranking: score descending, identifier ascending, stable output.

const analytics = require("./analytics");

function rankedCars(state) {
  const rows = [];
  const keys = Object.keys(state.cars);
  for (let i = 0; i < keys.length; i += 1) {
    const car = state.cars[keys[i]];
    const best = analytics.bestRace(state, car.cid);
    if (best === null) {
      continue;
    }
    rows.push({ score: analytics.raceScore(best.total, car.mass), cid: car.cid });
  }
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.cid < right.cid) {
      return -1;
    }
    if (left.cid > right.cid) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function cmdRank(state, args) {
  if (args.length > 0) {
    return ["ERR ARGS"];
  }
  const rows = rankedCars(state);
  const lines = ["RANK " + rows.length];
  let pos = 1;
  while (pos <= rows.length) {
    const row = rows[pos - 1];
    lines.push("RANK " + pos + " " + row.cid + " " + row.score);
    pos += 1;
  }
  return lines;
}

module.exports = { rankedCars, cmdRank };
