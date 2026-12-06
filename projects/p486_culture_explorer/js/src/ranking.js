"use strict";

function compareRank(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.year !== b.year) {
    return b.year - a.year;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function candidates(store, medium) {
  const out = [];
  for (const rec of store.ordered()) {
    if (medium === "*" || rec.medium === medium) {
      out.push(rec);
    }
  }
  return out;
}

function topK(store, medium, k) {
  const pool = candidates(store, medium);
  pool.sort(compareRank);
  if (k < pool.length) {
    return pool.slice(0, k);
  }
  return pool;
}

function render(rows) {
  const lines = ["RANK " + rows.length];
  let pos = 1;
  while (pos <= rows.length) {
    const rec = rows[pos - 1];
    lines.push("POS " + pos + " " + rec.id + " " + rec.score + " " + rec.year);
    pos += 1;
  }
  return lines;
}

module.exports = { compareRank, candidates, topK, render };
