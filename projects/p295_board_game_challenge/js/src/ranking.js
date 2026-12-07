"use strict";

const RANK_MIN = 1;

function compareCells(left, right) {
  if (left[2] !== right[2]) {
    return left[2] > right[2] ? -1 : 1;
  }
  if (left[0] !== right[0]) {
    return left[0] < right[0] ? -1 : 1;
  }
  if (left[1] !== right[1]) {
    return left[1] < right[1] ? -1 : 1;
  }
  return 0;
}

function collectRanked(board) {
  const cells = [];
  for (let r = 0; r < board.rows; r += 1) {
    const row = board.cost[r];
    for (let c = 0; c < board.cols; c += 1) {
      cells.push([r, c, row[c]]);
    }
  }
  const ordered = [];
  for (let i = 0; i < cells.length; i += 1) {
    let pos = ordered.length;
    while (pos > 0 && compareCells(ordered[pos - 1], cells[i]) > 0) {
      pos -= 1;
    }
    ordered.splice(pos, 0, cells[i]);
  }
  return ordered;
}

function clampRank(k, total) {
  return k > total ? total : k;
}

function rankQuery(board, k) {
  if (k < RANK_MIN) {
    return "ERR RANGE";
  }
  const total = board.rows * board.cols;
  const ordered = collectRanked(board);
  const emit = clampRank(k, total);
  const parts = ["OK RANK", String(emit)];
  let index = 0;
  while (index < emit) {
    const cell = ordered[index];
    parts.push(String(cell[0]));
    parts.push(String(cell[1]));
    parts.push(String(cell[2]));
    index += 1;
  }
  return parts.join(" ");
}

module.exports = { compareCells, collectRanked, clampRank, rankQuery };
