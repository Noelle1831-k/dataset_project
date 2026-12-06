"use strict";

const { validCategory } = require("./parser");

function collect(store, category) {
  const rows = [];
  for (const entry of store.entriesById()) {
    if (category !== null && entry.category !== category) {
      continue;
    }
    rows.push(entry);
  }
  return rows;
}

function listEntries(store, category, offset, limit) {
  const rows = collect(store, category);
  const total = rows.length;
  let start = offset;
  if (start > total) {
    start = total;
  }
  let end = start + limit;
  if (end > total) {
    end = total;
  }
  if (end < start) {
    end = start;
  }
  return rows.slice(start, end);
}

function countCategory(store, category) {
  let count = 0;
  for (const entry of store.items.values()) {
    if (entry.category === category) {
      count += 1;
    }
  }
  return count;
}

function parseFilter(text) {
  if (text === "*") {
    return { category: null, ok: true };
  }
  if (!validCategory(text)) {
    return { category: null, ok: false };
  }
  return { category: text, ok: true };
}

module.exports = { collect, listEntries, countCategory, parseFilter };
