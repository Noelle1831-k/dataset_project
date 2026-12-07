"use strict";

const { extremes } = require("./ranking");

function countUnits(store) {
  let total = 0;
  for (const rec of store.allUnits()) {
    total += 1;
  }
  return total;
}

function dimStats(store) {
  const groups = {};
  for (const rec of store.allUnits()) {
    const prior = groups[rec.dim];
    groups[rec.dim] = prior === undefined ? 1 : prior + 1;
  }
  return groups;
}

function factorSpan(store) {
  return extremes(store.allUnits());
}

function formatStats(store, hist) {
  const units = countUnits(store);
  const convs = hist.convCount();
  const undone = hist.undone;
  const dims = store.dimCount();
  const span = factorSpan(store);
  return "OK units=" + String(units) + " convs=" + String(convs) + " undone=" +
    String(undone) + " dims=" + String(dims) + " minf=" + String(span[0]) +
    " maxf=" + String(span[1]);
}

function formatDimReport(store) {
  const groups = dimStats(store);
  const keys = Object.keys(groups);
  const sorted = keys.slice().sort();
  const parts = ["OK", String(sorted.length)];
  for (const key of sorted) {
    parts.push(key + ":" + String(groups[key]));
  }
  return parts.join(" ");
}

module.exports = { countUnits, dimStats, factorSpan, formatStats, formatDimReport };
