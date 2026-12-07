"use strict";

// Aggregate security statistics: totals, integer mean, median and peak.

function medianOf(scores) {
  const size = scores.length;
  if (size === 0) {
    return 0;
  }
  const ordered = scores.slice();
  ordered.sort((left, right) => left - right);
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summarize(store) {
  const rows = store.sortedItems();
  let scanned = 0;
  let tampered = 0;
  let total = 0;
  let peak = 0;
  const scores = [];
  for (const item of rows) {
    if (item.status === "SCANNED") {
      scanned += 1;
    }
    if (item.tampered) {
      tampered += 1;
    }
    total += item.score;
    scores.push(item.score);
    if (item.score > peak) {
      peak = item.score;
    }
  }
  let average = 0;
  if (rows.length > 0) {
    average = Math.floor(total / rows.length);
  }
  return {
    count: rows.length,
    scanned,
    alerts: store.alerts,
    tampered,
    threshold: store.threshold,
    avg: average,
    median: medianOf(scores),
    max: peak,
    undo: store.history.length,
  };
}

function cmdStats(tokens, store) {
  if (tokens.length !== 0) {
    return "ERR SYNTAX";
  }
  const stats = summarize(store);
  return (
    "STATS count=" + stats.count + " scanned=" + stats.scanned +
    " alerts=" + stats.alerts + " tampered=" + stats.tampered +
    " threshold=" + stats.threshold + " avg=" + stats.avg +
    " median=" + stats.median + " max=" + stats.max +
    " undo=" + stats.undo
  );
}

module.exports = { medianOf, summarize, cmdStats };
