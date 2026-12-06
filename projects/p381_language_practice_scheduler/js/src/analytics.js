"use strict";

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function completionPct(target, logged) {
  if (target <= 0) {
    return 0;
  }
  return Math.floor((logged * 100) / target);
}

function averagePriority(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function summarize(store) {
  const count = store.count();
  const target = store.targetTotal();
  const logged = store.loggedTotal();
  const pct = completionPct(target, logged);
  const avgPriority = averagePriority(store.priorityTotal(), count);
  const median = lowerMedian(store.minutesHistogram());
  return { count, target, logged, pct, avgPriority, median };
}

function formatStats(summary) {
  return [
    "STATS",
    String(summary.count),
    String(summary.target),
    String(summary.logged),
    String(summary.pct),
    String(summary.avgPriority),
    String(summary.median),
  ].join(" ");
}

module.exports = { lowerMedian, completionPct, averagePriority, summarize, formatStats };
