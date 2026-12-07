"use strict";

const { EMPTY_ID } = require("./store");

function querySlot(board, row, col) {
  const idx = board.indexOf(row, col);
  if (idx < 0) {
    return { ok: false, code: "RANGE" };
  }
  return { ok: true, payload: [row, col, board.slots[idx]] };
}

function queryPiece(board, pid) {
  const piece = board.getPiece(pid);
  if (piece === null) {
    return { ok: false, code: "UNKNOWN_ID" };
  }
  return { ok: true, payload: [pid, piece.homeR, piece.homeC, piece.rot, piece.placed] };
}

function queryCorrect(board) {
  return { ok: true, payload: board.correctCount() };
}

function queryEmpty(board) {
  return { ok: true, payload: board.total - board.placedCount() };
}

function queryRow(board, row) {
  if (row < 0 || row >= board.rows) {
    return { ok: false, code: "RANGE" };
  }
  let filled = 0;
  let col = 0;
  while (col < board.cols) {
    if (board.slots[row * board.cols + col] !== EMPTY_ID) {
      filled += 1;
    }
    col += 1;
  }
  return { ok: true, payload: [row, filled, board.cols] };
}

function queryCol(board, col) {
  if (col < 0 || col >= board.cols) {
    return { ok: false, code: "RANGE" };
  }
  let filled = 0;
  let row = 0;
  while (row < board.rows) {
    if (board.slots[row * board.cols + col] !== EMPTY_ID) {
      filled += 1;
    }
    row += 1;
  }
  return { ok: true, payload: [col, filled, board.rows] };
}

function scanMisrotated(board) {
  const found = [];
  for (let i = 0; i < board.pieces.length; i += 1) {
    const piece = board.pieces[i];
    if (piece.placed < 0) {
      continue;
    }
    if (!piece.atHome(board.rows, board.cols)) {
      continue;
    }
    if (piece.rot === 0) {
      continue;
    }
    found.push(piece.pid);
  }
  return found;
}

function scanNeighbours(board, row, col) {
  const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1]];
  const result = [];
  for (let i = 0; i < dirs.length; i += 1) {
    const nr = row + dirs[i][0];
    const nc = col + dirs[i][1];
    const idx = board.indexOf(nr, nc);
    if (idx < 0) {
      continue;
    }
    result.push([nr, nc, board.slots[idx]]);
  }
  return result;
}

module.exports = {
  querySlot,
  queryPiece,
  queryCorrect,
  queryEmpty,
  queryRow,
  queryCol,
  scanMisrotated,
  scanNeighbours,
};
