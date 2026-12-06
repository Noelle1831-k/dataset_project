"use strict";

function computeStats(store) {
  const entries = store.entriesById();
  const count = entries.length;
  if (count === 0) {
    return {
      count: 0,
      total: 0,
      avg: 0,
      max: 0,
      min: 0,
      median: 0,
      cats: 0,
    };
  }
  let total = 0;
  let maximum = entries[0].minutes;
  let minimum = entries[0].minutes;
  for (const entry of entries) {
    total += entry.minutes;
    if (entry.minutes > maximum) {
      maximum = entry.minutes;
    }
    if (entry.minutes < minimum) {
      minimum = entry.minutes;
    }
  }
  const ordered = entries.map((entry) => entry.minutes);
  ordered.sort((left, right) => left - right);
  const median = ordered[Math.floor((count - 1) / 2)];
  return {
    count,
    total,
    avg: Math.floor(total / count),
    max: maximum,
    min: minimum,
    median,
    cats: store.categories().length,
  };
}

function formatStats(stats) {
  return (
    "STATS count=" + stats.count +
    " total=" + stats.total +
    " avg=" + stats.avg +
    " max=" + stats.max +
    " min=" + stats.min +
    " median=" + stats.median +
    " cats=" + stats.cats
  );
}

function categorySummary(store, category) {
  let count = 0;
  let total = 0;
  for (const entry of store.entriesById()) {
    if (entry.category !== category) {
      continue;
    }
    count += 1;
    total += entry.minutes;
  }
  if (count === 0) {
    return null;
  }
  const grand = store.totalMinutes();
  let share = 0;
  if (grand > 0) {
    share = Math.floor((total * 10000) / grand);
  }
  return {
    category,
    count,
    total,
    avg: Math.floor(total / count),
    share,
  };
}

function formatCategory(summary) {
  return (
    "CAT " + summary.category +
    " count=" + summary.count +
    " total=" + summary.total +
    " avg=" + summary.avg +
    " share=" + summary.share
  );
}

module.exports = { computeStats, formatStats, categorySummary, formatCategory };
