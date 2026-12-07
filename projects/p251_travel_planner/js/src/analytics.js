"use strict";

const { MODES } = require("./parser");

function cmdStats(store, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const legs = store.allSorted();
  const count = legs.length;
  let totalDist = 0;
  let totalCost = 0;
  let totalMins = 0;
  const costs = [];
  const modeCounts = {};
  for (let i = 0; i < MODES.length; i += 1) {
    modeCounts[MODES[i]] = 0;
  }
  for (let i = 0; i < legs.length; i += 1) {
    const leg = legs[i];
    totalDist += leg.dist;
    totalCost += leg.cost;
    totalMins += leg.mins;
    costs.push(leg.cost);
    modeCounts[leg.mode] += 1;
  }

  let median = 0;
  let mean = 0;
  if (count > 0) {
    costs.sort((a, b) => a - b);
    const middle = Math.floor(count / 2);
    if (count % 2 === 1) {
      median = costs[middle];
    } else {
      median = Math.floor((costs[middle - 1] + costs[middle]) / 2);
    }
    mean = Math.floor(totalMins / count);
  }

  const lines = [
    "COUNT " + count,
    "DIST " + totalDist,
    "COST " + totalCost,
    "MINS " + totalMins,
    "MEDIAN_COST " + median,
    "MEAN_MINS " + mean
  ];
  for (let i = 0; i < MODES.length; i += 1) {
    lines.push("MODE " + MODES[i] + " " + modeCounts[MODES[i]]);
  }
  lines.push("OK STATS");
  return lines;
}

module.exports = { cmdStats };
