"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function meanMinutes(items) {
  if (items.length === 0) {
    return 0;
  }
  let total = 0;
  for (const item of items) {
    total += item.minutes;
  }
  return Math.floor(total / items.length);
}

function medianMinutes(items) {
  if (items.length === 0) {
    return 0;
  }
  const values = items.map((item) => item.minutes);
  values.sort((left, right) => left - right);
  return values[Math.floor(values.length / 2)];
}

function stateCounts(items) {
  const counts = {};
  for (const state of parser.STATES) {
    counts[state] = 0;
  }
  for (const item of items) {
    counts[item.state] += 1;
  }
  return counts;
}

function buildStats(state) {
  const items = state.items;
  const lines = ["OK STATS " + items.length];
  const counts = stateCounts(items);
  for (const name of parser.STATES) {
    lines.push("STATUS " + name + " " + counts[name]);
  }
  for (let priority = 1; priority <= 5; priority += 1) {
    let tally = 0;
    for (const item of items) {
      if (item.priority === priority) {
        tally += 1;
      }
    }
    lines.push("PRIORITY " + priority + " " + tally);
  }
  lines.push("MEAN_MINUTES " + meanMinutes(items));
  lines.push("MEDIAN_MINUTES " + medianMinutes(items));
  if (items.length > 0) {
    const best = ranking.sortItems(items)[0];
    lines.push("MAX_SCORE " + best.tid + " " + ranking.score(best));
  } else {
    lines.push("MAX_SCORE - 0");
  }
  const unresolved = counts.OPEN + counts.PENDING;
  lines.push("UNRESOLVED " + unresolved);
  let escalations = 0;
  for (const item of items) {
    escalations += item.escalated;
  }
  lines.push("ESCALATED " + escalations);
  return lines;
}

module.exports = { meanMinutes, medianMinutes, stateCounts, buildStats };
