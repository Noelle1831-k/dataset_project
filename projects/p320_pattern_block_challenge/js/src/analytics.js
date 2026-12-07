'use strict';

const store = require('./store');

function boardCovered(state) {
  let covered = 0;
  for (const value of state.board) {
    if (value) {
      covered += 1;
    }
  }
  return covered;
}

function placedPieces(state) {
  const placed = [];
  for (const piece of state.pieces.values()) {
    if (piece.placed) {
      placed.push(piece);
    }
  }
  return placed;
}

function medianCells(pieces) {
  if (pieces.length === 0) {
    return 0;
  }
  const counts = pieces.map((piece) => store.cellCount(piece));
  counts.sort((left, right) => left - right);
  return counts[Math.floor((counts.length - 1) / 2)];
}

function statsLine(state) {
  const pieces = state.pieces.size;
  const placed = placedPieces(state);
  const covered = boardCovered(state);
  const area = state.width * state.height;
  const free = area - covered;
  const fillBp = Math.floor(covered * 10000 / area);
  let totalCells = 0;
  for (const piece of placed) {
    totalCells += store.cellCount(piece);
  }
  let meanX100 = 0;
  if (placed.length > 0) {
    meanX100 = Math.floor(totalCells * 100 / placed.length);
  }
  const median = medianCells(placed);
  return 'STATS pieces=' + pieces + ' placed=' + placed.length +
    ' covered=' + covered + ' free=' + free + ' fill_bp=' + fillBp +
    ' mean_cells_x100=' + meanX100 + ' median_cells=' + median;
}

function boardSnapshot(state) {
  const rows = [];
  for (let y = 0; y < state.height; y += 1) {
    let row = '';
    for (let x = 0; x < state.width; x += 1) {
      row += store.boardGet(state, x, y) ? '1' : '0';
    }
    rows.push(row);
  }
  return rows;
}

module.exports = { boardCovered, placedPieces, medianCells, statsLine, boardSnapshot };
