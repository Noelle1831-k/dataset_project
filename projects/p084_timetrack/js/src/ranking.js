"use strict";

function compareEntries(left, right) {
  if (left.minutes !== right.minutes) {
    return right.minutes - left.minutes;
  }
  if (left.category < right.category) {
    return -1;
  }
  if (left.category > right.category) {
    return 1;
  }
  if (left.entryId < right.entryId) {
    return -1;
  }
  if (left.entryId > right.entryId) {
    return 1;
  }
  return 0;
}

function collectPool(store, category) {
  const pool = [];
  for (const entry of store.entriesById()) {
    if (category !== null && entry.category !== category) {
      continue;
    }
    pool.push(entry);
  }
  return pool;
}

function selectTop(store, limit, category) {
  const pool = collectPool(store, category);
  pool.sort(compareEntries);
  if (limit <= 0) {
    return [];
  }
  if (pool.length > limit) {
    return pool.slice(0, limit);
  }
  return pool;
}

module.exports = { compareEntries, collectPool, selectTop };
