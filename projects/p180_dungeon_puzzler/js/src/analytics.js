"use strict";

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort(function (a, b) { return a - b; });
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function hardCount(store) {
  let count = 0;
  for (let i = 0; i < store.puzzles.length; i += 1) {
    if (store.puzzles[i].difficulty >= 70) {
      count += 1;
    }
  }
  return count;
}

function doStats(store) {
  const diffs = [];
  let solved = 0;
  for (let i = 0; i < store.puzzles.length; i += 1) {
    const puzzle = store.puzzles[i];
    diffs.push(puzzle.difficulty);
    if (puzzle.solved === 1) {
      solved += 1;
    }
  }
  let maximum = 0;
  for (let i = 0; i < diffs.length; i += 1) {
    if (diffs[i] > maximum) {
      maximum = diffs[i];
    }
  }
  const line = "STATS " + String(store.puzzles.length) + " " + String(solved) + " " +
    String(store.score) + " " + String(store.gold) + " " + String(store.moves) + " " +
    String(meanOf(diffs)) + " " + String(medianOf(diffs)) + " " + String(maximum) + " " +
    String(hardCount(store));
  return [line];
}

function doState(store, hist) {
  const line = "STATE " + String(store.room) + " " + String(store.rooms) + " " +
    String(store.gold) + " " + String(store.score) + " " + String(store.moves) + " " +
    String(store.seq) + " " + String(hist.size());
  return [line];
}

module.exports = { meanOf, medianOf, hardCount, doStats, doState };
