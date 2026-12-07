"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

const MAX_BUDGET = 100000000;

function meanScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  return Math.floor(total / scores.length);
}

function medianScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice();
  ordered.sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function extremes(scores) {
  if (scores.length === 0) {
    return { high: 0, low: 0 };
  }
  let high = scores[0];
  let low = scores[0];
  for (const value of scores) {
    if (value > high) {
      high = value;
    }
    if (value < low) {
      low = value;
    }
  }
  return { high: high, low: low };
}

function runStats(storeObj, args) {
  if (args.length !== 0) {
    return { err: "ARG", lines: [] };
  }
  const counts = storeObj.statusCounts();
  const scores = [];
  let spentTotal = 0;
  let estimateTotal = 0;
  let lateCount = 0;
  for (const task of storeObj.tasks) {
    scores.push(ranking.scoreOf(task));
    spentTotal += task.spent;
    estimateTotal += task.estimate;
    if (task.isOverdue()) {
      lateCount += 1;
    }
  }
  const bounds = extremes(scores);
  const lines = [];
  lines.push("STATS total=" + storeObj.size() + " done=" + counts.DONE +
    " active=" + counts.ACTIVE + " open=" + counts.OPEN);
  lines.push("TIME spent=" + spentTotal + " est=" + estimateTotal);
  lines.push("EFF avg=" + meanScore(scores) + " median=" + medianScore(scores) +
    " max=" + bounds.high + " min=" + bounds.low);
  lines.push("LATE count=" + lateCount);
  return { err: null, lines: lines };
}

function dueCandidates(storeObj, day) {
  const picked = [];
  for (const task of storeObj.tasks) {
    if (task.isFinished()) {
      continue;
    }
    if (task.deadline > day) {
      continue;
    }
    picked.push(task);
  }
  return picked;
}

function comparePlan(a, b) {
  if (a.deadline !== b.deadline) {
    return a.deadline - b.deadline;
  }
  if (a.estimate !== b.estimate) {
    return a.estimate - b.estimate;
  }
  if (a.tid < b.tid) {
    return -1;
  }
  if (a.tid > b.tid) {
    return 1;
  }
  return 0;
}

function runPlan(storeObj, args) {
  if (args.length !== 2) {
    return { err: "ARG", lines: [] };
  }
  const day = parser.parseNonNegative(args[0]);
  const budget = parser.parseNonNegative(args[1]);
  if (day === null || budget === null || budget > MAX_BUDGET) {
    return { err: "ARG", lines: [] };
  }
  const candidates = dueCandidates(storeObj, day).sort(comparePlan);
  const chosen = [];
  let used = 0;
  let skipped = 0;
  for (const task of candidates) {
    if (used + task.estimate > budget) {
      skipped += 1;
      continue;
    }
    used += task.estimate;
    chosen.push(task);
  }
  const lines = ["PLAN day=" + day + " budget=" + budget + " chosen=" +
    chosen.length + " used=" + used + " skipped=" + skipped];
  let pos = 0;
  let cum = 0;
  for (const task of chosen) {
    pos += 1;
    cum += task.estimate;
    lines.push("P " + pos + " " + task.tid + " " + task.deadline + " " +
      task.estimate + " " + cum);
  }
  lines.push("END");
  return { err: null, lines: lines };
}

module.exports = {
  MAX_BUDGET,
  meanScore,
  medianScore,
  extremes,
  runStats,
  dueCandidates,
  comparePlan,
  runPlan
};
