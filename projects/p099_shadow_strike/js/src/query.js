"use strict";

const store = require("./store");

function selectTargets(state, zone, status, minValue) {
  const matches = [];
  for (const target of state.targets.values()) {
    if (zone !== "-" && target.zone !== zone) {
      continue;
    }
    if (status === "active" && target.status !== 0) {
      continue;
    }
    if (status === "down" && target.status !== 1) {
      continue;
    }
    if (target.value < minValue) {
      continue;
    }
    matches.push(target);
  }
  matches.sort((left, right) => {
    if (left.tid < right.tid) {
      return -1;
    }
    if (left.tid > right.tid) {
      return 1;
    }
    return 0;
  });
  return matches;
}

function runQuery(state, zone, status, minValue) {
  const matches = selectTargets(state, zone, status, minValue);
  if (matches.length === 0) {
    return "NONE";
  }
  const lines = [];
  for (const target of matches) {
    lines.push(
      "T " + target.tid + " " + target.zone + " " + target.difficulty +
      " " + target.value + " " + store.statusName(target) + " " + target.attempts
    );
  }
  return lines.join("\n");
}

module.exports = { selectTargets, runQuery };
