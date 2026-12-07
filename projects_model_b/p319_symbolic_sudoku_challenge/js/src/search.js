"use strict";
// Deterministic candidate scan, hint ranking and row-major tie breaking.
const { EMPTY, SIZE } = require("./domain");

function emptyCoordinates(registry) {
  const found = [];
  for (let row = 1; row <= SIZE; row += 1) {
    for (let col = 1; col <= SIZE; col += 1) {
      if (registry.valueAt(row, col) === EMPTY) found.push([row, col]);
    }
  }
  return found;
}

function totalCandidates(registry) {
  let total = 0;
  emptyCoordinates(registry).forEach(([row, col]) => { total += registry.candidateValues(row, col).length; });
  return total;
}

function bestHint(registry) {
  let best = null;
  emptyCoordinates(registry).forEach(([row, col]) => {
    const values = registry.candidateValues(row, col);
    if (values.length === 0) return;
    if (best === null || values.length < best.candidates ||
        (values.length === best.candidates && (row < best.row || (row === best.row && col < best.col)))) {
      best = { row, col, value: values[0], candidates: values.length };
    }
  });
  return best;
}

function rankEmptyCells(registry) {
  const ranked = [];
  emptyCoordinates(registry).forEach(([row, col]) => {
    const values = registry.candidateValues(row, col);
    if (values.length > 0) ranked.push({ row, col, value: values[0], candidates: values.length });
  });
  ranked.sort((left, right) => left.candidates - right.candidates || left.row - right.row || left.col - right.col);
  return ranked;
}

module.exports = { emptyCoordinates, totalCandidates, bestHint, rankEmptyCells };
