"use strict";

function scoreRun(run) {
  const distance = Math.abs(run.height - 1 - run.posR) + Math.abs(run.width - 1 - run.posC);
  const progress = Math.max(0, 1200 - distance * 35);
  const base = 400 + run.level * 80;
  let bonus = 0;
  if (run.status === "ESCAPED") {
    bonus = 600;
  } else if (run.status === "EXHAUSTED") {
    bonus = -250;
  }
  return Math.max(0, base + progress + run.energy * 2 - run.traps * 30 + bonus);
}

function meanValue(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = [...values].sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = [...values].sort((left, right) => left - right);
  let rank = Math.floor((percent * ordered.length + 99) / 100) - 1;
  rank = Math.max(0, Math.min(rank, ordered.length - 1));
  return ordered[rank];
}

function countOutliers(values, medianSteps) {
  if (values.length === 0) {
    return 0;
  }
  return values.filter((value) => value > medianSteps * 2).length;
}

function formatRanking(ranked) {
  if (ranked.length === 0) {
    return "none";
  }
  return ranked.map((item) => `R${item.run.runId}:${item.value}`).join(",");
}

module.exports = {
  scoreRun, meanValue, medianValue, percentile, countOutliers, formatRanking,
};
