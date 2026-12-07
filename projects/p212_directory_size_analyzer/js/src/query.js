"use strict";

function matches(record, low, high, owner) {
  if (record.size < low || record.size > high) {
    return false;
  }
  if (owner !== "*" && record.owner !== owner) {
    return false;
  }
  return true;
}

function queryRange(store, low, high, owner) {
  const hits = [];
  const rows = store.snapshot();
  for (let i = 0; i < rows.length; i += 1) {
    if (!matches(rows[i], low, high, owner)) {
      continue;
    }
    hits.push(rows[i]);
  }
  hits.sort((left, right) => left.id - right.id);
  return hits;
}

function renderRows(records) {
  const lines = [];
  for (let i = 0; i < records.length; i += 1) {
    lines.push(`DIR ${records[i].label()}`);
  }
  return lines;
}

module.exports = { matches, queryRange, renderRows };
