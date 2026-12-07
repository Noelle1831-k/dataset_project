"use strict";
// LIFO snapshot journal for complete transactional rollback.
const MAX_HISTORY = 2048;

function copyCounters(counters) {
  return { moves: counters.moves, hints: counters.hints, undos: counters.undos };
}

function capture(registry, counters) {
  return { grid: registry.grid.slice(), counters: copyCounters(counters) };
}

function createJournal() {
  const entries = [];

  function trimOverflow() {
    while (entries.length > MAX_HISTORY) entries.shift();
  }

  function record(registry, counters) {
    entries.push(capture(registry, counters));
    trimOverflow();
  }

  function pop() {
    if (entries.length === 0) return null;
    return entries.pop();
  }

  function peek() {
    if (entries.length === 0) return null;
    return captureFrom(entries[entries.length - 1]);
  }

  function captureFrom(snapshot) {
    return { grid: snapshot.grid.slice(), counters: copyCounters(snapshot.counters) };
  }

  function latestGrid() {
    if (entries.length === 0) return null;
    return entries[entries.length - 1].grid.slice();
  }

  function clear() { entries.length = 0; }
  function size() { return entries.length; }
  function capacity() { return MAX_HISTORY; }
  function isEmpty() { return entries.length === 0; }

  return { record, pop, peek, latestGrid, clear, size, capacity, isEmpty };
}

module.exports = { createJournal, capture, MAX_HISTORY };
