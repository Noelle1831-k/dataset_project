"use strict";

const { idiv } = require("./domain");
const { scoreOf } = require("./domain");

function medianOf(values) {
  // Lower-middle median for odd counts, truncated mean for even counts.
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return idiv(ordered[mid - 1] + ordered[mid], 2);
}

function percentileNearest(ordered, percent) {
  // Nearest-rank percentile over an already ascending list.
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  let index = idiv(percent * size + 99, 100) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= size) {
    index = size - 1;
  }
  return ordered[index];
}

function summarise(registry) {
  // Build the STATS line for the current registry contents.
  if (registry.isEmpty()) {
    return { lines: [], err: "EMPTY" };
  }
  const scores = registry.sortedPresets().map((preset) => scoreOf(preset));
  const ordered = scores.slice().sort((a, b) => a - b);
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  const count = ordered.length;
  const mean = idiv(total, count);
  const median = medianOf(ordered);
  const p95 = percentileNearest(ordered, 95);
  const line =
    `STATS count=${count} mean=${mean} median=${median} p95=${p95}` +
    ` min=${ordered[0]} max=${ordered[count - 1]}`;
  return { lines: [line], err: null };
}

function formatMatch(preset) {
  return `MATCH id=${preset.id} score=${scoreOf(preset)}`;
}

function formatError(code) {
  return `ERR ${code}`;
}

module.exports = { medianOf, percentileNearest, summarise, formatMatch, formatError };
