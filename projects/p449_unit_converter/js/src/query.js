"use strict";

const { sortUnits } = require("./ranking");

function selectUnits(store, dim) {
  let records = [];
  if (dim === null || dim === undefined) {
    records = store.allUnits();
  } else {
    records = store.dimUnits(dim);
  }
  return sortUnits(records);
}

function formatUnit(rec) {
  return rec.name + ":" + rec.dim + ":" + rec.factor + ":" + rec.offset;
}

function listUnits(store, dim) {
  const records = selectUnits(store, dim);
  const parts = ["OK", String(records.length)];
  for (const rec of records) {
    parts.push(formatUnit(rec));
  }
  return parts.join(" ");
}

function scanFactor(store, dim, low, high) {
  const hits = [];
  for (const rec of selectUnits(store, dim)) {
    if (rec.factor >= low && rec.factor <= high) {
      hits.push(rec);
    }
  }
  return hits;
}

function countMatches(store, dim, low, high) {
  let total = 0;
  for (const rec of selectUnits(store, dim)) {
    if (rec.factor < low) {
      continue;
    }
    if (rec.factor > high) {
      continue;
    }
    total += 1;
  }
  return total;
}

module.exports = { selectUnits, formatUnit, listUnits, scanFactor, countMatches };
