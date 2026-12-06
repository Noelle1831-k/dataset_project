"use strict";

// Aggregate statistics and sliding-window trend detection.

const parser = require("./parser");
const query = require("./query");

const BASIS = 10000;

function meanSeverity(items) {
  if (items.length === 0) {
    return 0;
  }
  let total = 0;
  for (const item of items) {
    total += item.severity;
  }
  return Math.floor((total * BASIS) / items.length);
}

function medianSeverity(items) {
  if (items.length === 0) {
    return 0;
  }
  const values = items.map((item) => item.severity).sort((a, b) => a - b);
  const size = values.length;
  if (size % 2 === 1) {
    return values[(size - 1) / 2];
  }
  const low = values[size / 2 - 1];
  const high = values[size / 2];
  return Math.floor((low + high) / 2);
}

function totalsBySymptom(items) {
  const totals = new Map();
  for (const item of items) {
    const prior = totals.get(item.symptom);
    if (prior === undefined) {
      totals.set(item.symptom, item.severity);
    } else {
      totals.set(item.symptom, prior + item.severity);
    }
  }
  return totals;
}

function peakSymptom(items) {
  const totals = totalsBySymptom(items);
  if (totals.size === 0) {
    return "-";
  }
  const names = Array.from(totals.keys()).sort();
  let bestName = "-";
  let bestTotal = -1;
  for (const name of names) {
    const value = totals.get(name);
    if (value > bestTotal) {
      bestTotal = value;
      bestName = name;
    }
  }
  return bestName;
}

function handleStats(ctx) {
  const items = ctx.store.records;
  let duration = 0;
  for (const item of items) {
    duration += item.duration;
  }
  const line = "S count=" + String(items.length) +
    " symptoms=" + String(query.countSymptoms(ctx)) +
    " total=" + String(duration) +
    " mean=" + String(meanSeverity(items)) +
    " median=" + String(medianSeverity(items)) +
    " peak=" + peakSymptom(items);
  return [line, "END 1"];
}

function trendWindow(items, window) {
  const ordered = items.slice().sort((a, b) => (a.day - b.day) || (a.id - b.id));
  const size = ordered.length;
  let width = window;
  if (width > size) {
    width = size;
  }
  let running = 0;
  for (let i = 0; i < width; i += 1) {
    running += ordered[i].severity;
  }
  let bestSum = running;
  let bestStart = 0;
  let start = 0;
  while (start + width < size) {
    running -= ordered[start].severity;
    running += ordered[start + width].severity;
    start += 1;
    if (running > bestSum) {
      bestSum = running;
      bestStart = start;
    }
  }
  const head = ordered[bestStart];
  const mean = Math.floor((bestSum * BASIS) / width);
  return { day: head.day, mean };
}

function handleTrend(ctx, toks) {
  const selector = toks[1];
  if (!parser.isSelector(selector)) {
    return ["ERR BAD_SYMPTOM"];
  }
  const window = parser.parseRange(toks[2], 1, 20);
  if (window === null) {
    return ["ERR BAD_WINDOW"];
  }
  const items = query.collect(ctx, selector);
  if (items.length === 0) {
    return ["T " + selector + " 0 -1 0", "END 1"];
  }
  const result = trendWindow(items, window);
  const line = "T " + selector + " " + String(items.length) + " " +
    String(result.day) + " " + String(result.mean);
  return [line, "END 1"];
}

module.exports = {
  BASIS,
  meanSeverity,
  medianSeverity,
  peakSymptom,
  handleStats,
  trendWindow,
  handleTrend,
};
