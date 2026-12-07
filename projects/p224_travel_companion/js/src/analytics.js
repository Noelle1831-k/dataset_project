"use strict";

const { MODES } = require("./parser");

function durationOf(leg) {
  return leg.end - leg.start;
}

function speedIndex(leg) {
  const dur = leg.end - leg.start;
  if (dur <= 0) {
    return 0;
  }
  return Math.floor((leg.dist * 6000) / dur);
}

function valueOf(leg) {
  return speedIndex(leg) + Math.floor((leg.dist * 50) / (leg.cost + 1));
}

function routeLine(leg) {
  return "ROUTE " + leg.id + " " + leg.name + " " + leg.mode + " " +
    leg.start + " " + leg.end + " " + durationOf(leg) + " " + leg.dist + " " +
    leg.cost + " " + valueOf(leg);
}

function lowerMedian(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  if (ordered.length === 0) {
    return 0;
  }
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function bestLeg(store) {
  let best = null;
  let bestValue = -1;
  for (const rid of store.sortedIds()) {
    const leg = store.get(rid);
    const cand = valueOf(leg);
    if (cand > bestValue) {
      best = leg;
      bestValue = cand;
    }
  }
  return best;
}

function stats(store) {
  const ids = store.sortedIds();
  const count = ids.length;
  let totalDist = 0;
  let totalDur = 0;
  let totalCost = 0;
  const durations = [];
  for (const rid of ids) {
    const leg = store.get(rid);
    totalDist += leg.dist;
    totalCost += leg.cost;
    const span = durationOf(leg);
    totalDur += span;
    durations.push(span);
  }
  if (count === 0) {
    return ["STATS 0 0 0 0 0 0 0 -", "MODES 0 0 0 0 0 0"];
  }
  const best = bestLeg(store);
  const lines = ["STATS " + count + " " + totalDist + " " + totalDur + " " +
    totalCost + " " + Math.floor(totalDur / count) + " " +
    lowerMedian(durations) + " " + Math.floor(totalCost / count) + " " +
    best.id];
  const counts = [];
  for (const mode of MODES) {
    let tally = 0;
    for (const rid of ids) {
      if (store.get(rid).mode === mode) {
        tally += 1;
      }
    }
    counts.push(String(tally));
  }
  lines.push("MODES " + counts.join(" "));
  return lines;
}

module.exports = {
  durationOf, speedIndex, valueOf, routeLine, lowerMedian, bestLeg, stats
};
