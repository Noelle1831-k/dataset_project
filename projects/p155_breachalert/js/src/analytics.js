"use strict";

const { VALID_STATES } = require("./parser");

function median(values) {
  values.sort((a, b) => a - b);
  const n = values.length;
  if (n % 2 === 1) {
    return values[(n - 1) / 2];
  }
  return Math.floor((values[n / 2 - 1] + values[n / 2]) / 2);
}

function cmdStats(store) {
  const n = store.items.length;
  if (n === 0) {
    return ["OK 0 0 0 0 0 0 0 0"];
  }
  let total = 0;
  let maxRisk = 0;
  const risks = [];
  const counts = {};
  for (const state of VALID_STATES) {
    counts[state] = 0;
  }
  for (const item of store.items) {
    total += item.risk;
    risks.push(item.risk);
    if (item.risk > maxRisk) {
      maxRisk = item.risk;
    }
    if (item.state in counts) {
      counts[item.state] += 1;
    }
  }
  const mean = Math.floor(total / n);
  const mid = median(risks);
  return ["OK " + n + " " + total + " " + mean + " " + mid + " " + maxRisk +
    " " + counts.OPEN + " " + counts.TRIAGED + " " + counts.CLOSED];
}

module.exports = { median, cmdStats };
