"use strict";

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(kind, score, board, registry) {
    entries.push({
      kind,
      score: Math.trunc(score),
      board: board.clone(),
      registry: registry.snapshot()
    });
  }

  function size() {
    return entries.length;
  }

  function totalPoints() {
    let total = 0;
    for (const entry of entries) total += entry.score;
    return total;
  }

  function pointValues() {
    const values = [];
    for (const entry of entries) values.push(entry.score);
    return values;
  }

  function rewind(count) {
    if (entries.length === 0) return null;
    const actual = Math.min(count, entries.length);
    const oldest = entries[entries.length - actual];
    entries.splice(entries.length - actual, actual);
    return { entry: oldest, actual };
  }

  return { clear, record, size, totalPoints, pointValues, rewind };
}

module.exports = { createJournal };
