"use strict";

const { scoreOf, tierOf } = require("./store");
const { validPlan } = require("./parser");
const { order } = require("./ranking");

function totalOf(records) {
  let total = 0;
  for (const record of records) {
    total += scoreOf(record);
  }
  return total;
}

function averageOf(records) {
  if (records.length === 0) {
    return 0;
  }
  return Math.floor(totalOf(records) / records.length);
}

function sortedScores(records) {
  const scores = [];
  for (const record of records) {
    scores.push(scoreOf(record));
  }
  scores.sort((a, b) => a - b);
  return scores;
}

function medianOf(records) {
  const scores = sortedScores(records);
  if (scores.length === 0) {
    return 0;
  }
  return scores[Math.floor((scores.length - 1) / 2)];
}

function extremes(records) {
  const scores = sortedScores(records);
  if (scores.length === 0) {
    return [0, 0];
  }
  return [scores[0], scores[scores.length - 1]];
}

function tierCounts(records) {
  const counts = { A: 0, B: 0, C: 0, D: 0 };
  for (const record of records) {
    counts[tierOf(scoreOf(record))] += 1;
  }
  return counts;
}

function bestOf(records) {
  if (records.length === 0) {
    return null;
  }
  const ranked = order(records, "score", -1);
  return ranked[0];
}

function selectPlan(store, plan) {
  if (plan === "*") {
    return store.records();
  }
  return store.filterPlan(plan);
}

function runStats(store, args) {
  if (args.length > 1) {
    return "ERR ARGS";
  }
  let plan = "*";
  if (args.length === 1) {
    plan = args[0];
    if (plan !== "*" && !validPlan(plan)) {
      return "ERR PLAN";
    }
  }
  const records = selectPlan(store, plan);
  const lines = ["COUNT " + String(records.length)];
  if (records.length === 0) {
    lines.push("AVG_SCORE NONE");
    lines.push("MEDIAN_SCORE NONE");
    lines.push("MIN_SCORE NONE");
    lines.push("MAX_SCORE NONE");
    lines.push("TIERS A 0 B 0 C 0 D 0");
    lines.push("TOP NONE");
    return lines.join("\n");
  }
  const counts = tierCounts(records);
  const [low, high] = extremes(records);
  lines.push("AVG_SCORE " + String(averageOf(records)));
  lines.push("MEDIAN_SCORE " + String(medianOf(records)));
  lines.push("MIN_SCORE " + String(low));
  lines.push("MAX_SCORE " + String(high));
  lines.push("TIERS A " + String(counts.A) + " B " + String(counts.B)
    + " C " + String(counts.C) + " D " + String(counts.D));
  const top = bestOf(records);
  lines.push("TOP " + top.id + " " + String(scoreOf(top)));
  return lines.join("\n");
}

module.exports = {
  totalOf, averageOf, sortedScores, medianOf, extremes,
  tierCounts, bestOf, selectPlan, runStats,
};
