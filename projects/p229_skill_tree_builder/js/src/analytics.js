"use strict";

const store = require("./store");

function medianPower(state) {
  const powers = [];
  for (const node of state.nodes.values()) {
    if (node.learned) {
      powers.push(node.power);
    }
  }
  powers.sort((a, b) => a - b);
  const size = powers.length;
  if (size === 0) {
    return 0;
  }
  if (size % 2 === 1) {
    return powers[Math.floor(size / 2)];
  }
  return Math.floor((powers[size / 2 - 1] + powers[size / 2]) / 2);
}

function averagePower(state) {
  const learned = store.learnedCount(state);
  if (learned === 0) {
    return 0;
  }
  let total = 0;
  for (const node of state.nodes.values()) {
    if (node.learned) {
      total += node.power;
    }
  }
  return Math.floor(total / learned);
}

function score(state) {
  let power = 0;
  for (const node of state.nodes.values()) {
    if (node.learned) {
      power += node.power;
    }
  }
  const used = store.usedPoints(state);
  return Math.floor(power * 100 / Math.max(1, used));
}

function report(state) {
  const nodes = store.nodeCount(state);
  const learned = store.learnedCount(state);
  const used = store.usedPoints(state);
  const remaining = state.total - used;
  let power = 0;
  for (const node of state.nodes.values()) {
    if (node.learned) {
      power += node.power;
    }
  }
  const average = averagePower(state);
  const median = medianPower(state);
  return "STATS nodes=" + nodes + " learned=" + learned + " remaining=" +
    remaining + " used=" + used + " power=" + power + " avg=" + average +
    " median=" + median + " score=" + score(state);
}

module.exports = { medianPower, averagePower, score, report };
