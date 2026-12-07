"use strict";

const mutations = require("./mutations");

const GRADES = ["SIMPLE", "LOW", "MEDIUM", "HIGH", "CRITICAL"];

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function gradeCounts(items) {
  const buckets = [0, 0, 0, 0, 0];
  for (let index = 0; index < items.length; index += 1) {
    const grade = mutations.gradeOf(mutations.scoreOf(items[index]));
    const position = GRADES.indexOf(grade);
    buckets[position] += 1;
  }
  return buckets;
}

function peakItem(items) {
  let best = null;
  let bestScore = -1;
  for (let index = 0; index < items.length; index += 1) {
    const score = mutations.scoreOf(items[index]);
    if (score > bestScore) {
      bestScore = score;
      best = items[index];
    }
  }
  return { item: best, score: bestScore };
}

function runStats(registry, tokens) {
  if (tokens.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  const items = registry.itemsSorted();
  const scores = items.map((item) => mutations.scoreOf(item));
  const peak = peakItem(items);
  const buckets = gradeCounts(items);
  const lines = ["STATS " + items.length];
  lines.push("AVG " + meanOf(scores));
  lines.push("MEDIAN " + medianOf(scores));
  if (peak.item === null) {
    lines.push("MAX 0 -");
  } else {
    lines.push("MAX " + peak.score + " " + peak.item.id);
  }
  lines.push("GCOUNT " + buckets.join(" "));
  return lines;
}

module.exports = { GRADES, meanOf, medianOf, gradeCounts, peakItem, runStats };
