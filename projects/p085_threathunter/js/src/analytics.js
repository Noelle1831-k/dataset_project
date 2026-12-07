"use strict";

const parser = require("./parser");

function scoreSummary(events) {
  const count = events.length;
  if (count === 0) {
    return { count: 0, total: 0, avg: 0, median: 0, max: 0, min: 0 };
  }
  let total = 0;
  let highest = parser.SCORE_MIN;
  let lowest = parser.SCORE_MAX;
  const scores = [];
  for (let i = 0; i < events.length; i += 1) {
    const score = events[i].score;
    total += score;
    if (score > highest) {
      highest = score;
    }
    if (score < lowest) {
      lowest = score;
    }
    scores.push(score);
  }
  scores.sort((a, b) => a - b);
  const middle = Math.floor(count / 2);
  let median = 0;
  if (count % 2 === 1) {
    median = scores[middle];
  } else {
    median = Math.floor((scores[middle - 1] + scores[middle]) / 2);
  }
  return {
    count: count,
    total: total,
    avg: Math.floor(total / count),
    median: median,
    max: highest,
    min: lowest,
  };
}

function categoryTotals(events) {
  const buckets = new Map();
  for (let i = 0; i < events.length; i += 1) {
    const event = events[i];
    if (!buckets.has(event.cat)) {
      buckets.set(event.cat, [0, 0]);
    }
    const cell = buckets.get(event.cat);
    cell[0] += 1;
    cell[1] += event.score;
  }
  return buckets;
}

function cmdStats(store, args) {
  if (args.length !== 0) {
    return ["ERR E_CMD"];
  }
  const events = store.values();
  const summary = scoreSummary(events);
  const buckets = categoryTotals(events);
  const head = "OK " + String(summary.count) + " " + String(summary.total) + " " +
    String(summary.avg) + " " + String(summary.median) + " " +
    String(summary.max) + " " + String(summary.min) + " " + String(buckets.size);
  const lines = [head];
  const keys = Array.from(buckets.keys());
  keys.sort();
  for (let i = 0; i < keys.length; i += 1) {
    const cell = buckets.get(keys[i]);
    lines.push(keys[i] + " " + String(cell[0]) + " " + String(cell[1]));
  }
  return lines;
}

function widestWindow(events, window) {
  if (events.length === 0) {
    return { best: 0, start: 0 };
  }
  const ordered = events.slice();
  ordered.sort((a, b) => {
    if (a.ts !== b.ts) {
      return a.ts - b.ts;
    }
    return a.eid - b.eid;
  });
  let best = 0;
  let bestStart = 0;
  let left = 0;
  let right = 0;
  while (right < ordered.length) {
    while (ordered[right].ts - ordered[left].ts > window) {
      left += 1;
    }
    const span = right - left + 1;
    if (span > best) {
      best = span;
      bestStart = ordered[left].ts;
    }
    right += 1;
  }
  return { best: best, start: bestStart };
}

function cmdHunt(store, args) {
  if (args.length !== 2) {
    return ["ERR E_CMD"];
  }
  const window = parser.parseInteger(args[0], 1, parser.WINDOW_MAX);
  if (window === null) {
    return ["ERR E_RANGE"];
  }
  const mincount = parser.parseInteger(args[1], 2, parser.MINCOUNT_MAX);
  if (mincount === null) {
    return ["ERR E_RANGE"];
  }
  const grouped = new Map();
  const events = store.values();
  for (let i = 0; i < events.length; i += 1) {
    const event = events[i];
    if (!grouped.has(event.host)) {
      grouped.set(event.host, []);
    }
    grouped.get(event.host).push(event);
  }
  const hits = [];
  const keys = Array.from(grouped.keys());
  for (let i = 0; i < keys.length; i += 1) {
    const cell = widestWindow(grouped.get(keys[i]), window);
    if (cell.best >= mincount) {
      hits.push({ best: cell.best, host: keys[i], start: cell.start });
    }
  }
  hits.sort((a, b) => {
    if (a.best !== b.best) {
      return b.best - a.best;
    }
    return a.host < b.host ? -1 : 1;
  });
  const lines = ["OK " + String(hits.length)];
  for (let i = 0; i < hits.length; i += 1) {
    lines.push(hits[i].host + " " + String(hits[i].best) + " " + String(hits[i].start));
  }
  return lines;
}

module.exports = { scoreSummary, categoryTotals, cmdStats, widestWindow, cmdHunt };
