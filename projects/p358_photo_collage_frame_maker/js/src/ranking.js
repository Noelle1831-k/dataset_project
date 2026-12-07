"use strict";

const parser = require("./parser");
const store = require("./store");

function better(candidate, current) {
  const areaA = store.areaOf(candidate);
  const areaB = store.areaOf(current);
  if (areaA !== areaB) {
    return areaA > areaB;
  }
  return candidate.pid < current.pid;
}

function selectTop(places, limit) {
  const remaining = places.slice();
  const chosen = [];
  while (remaining.length > 0 && chosen.length < limit) {
    let bestIndex = 0;
    for (let i = 1; i < remaining.length; i += 1) {
      if (better(remaining[i], remaining[bestIndex])) {
        bestIndex = i;
      }
    }
    chosen.push(remaining[bestIndex]);
    remaining.splice(bestIndex, 1);
  }
  return chosen;
}

function cmdRank(state, args) {
  const vals = parser.intArgs(args, 1);
  if (vals === null) {
    return "ERR E_ARGS";
  }
  const limit = vals[0];
  if (limit < 1 || limit > 1000) {
    return "ERR E_RANGE";
  }
  if (!state.hasCanvas()) {
    return "ERR E_NO_CANVAS";
  }
  const chosen = selectTop(Array.from(state.places.values()), limit);
  const lines = ["RANK " + chosen.length];
  for (let i = 0; i < chosen.length; i += 1) {
    lines.push("R " + chosen[i].pid + " " + store.areaOf(chosen[i]));
  }
  return lines.join("\n");
}

module.exports = { cmdRank, selectTop, better };
