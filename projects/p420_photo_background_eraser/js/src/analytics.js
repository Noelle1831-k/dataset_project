"use strict";

const store = require("./store");

function coverageBp(foreground, total) {
  if (total <= 0) {
    return 0;
  }
  return Math.floor((foreground * 10000) / total);
}

function meanRowMilli(foreground, rows) {
  if (rows <= 0) {
    return 0;
  }
  return Math.floor((foreground * 1000) / rows);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function statsLine(canvas) {
  const total = canvas.area();
  const foreground = store.countValue(canvas, 1);
  const background = total - foreground;
  const rows = store.rowCounts(canvas);
  const parts = [
    "STATS",
    String(foreground),
    String(background),
    String(total),
    String(coverageBp(foreground, total)),
    String(meanRowMilli(foreground, rows.length)),
    String(medianOf(rows)),
  ];
  return parts.join(" ");
}

module.exports = { coverageBp, meanRowMilli, medianOf, statsLine };
