"use strict";

const { indexOf } = require("./store");
const { hasConflict } = require("./query");

const OK = "OK";
const NO_INIT = "NO_INIT";
const BAD_ARGS = "BAD_ARGS";
const RANGE = "RANGE";
const GIVEN = "GIVEN";
const CONFLICT = "CONFLICT";
const EMPTY = "EMPTY";
const COMPLETE = "COMPLETE";
const NO_SOLUTION = "NO_SOLUTION";

function noteInvalid(board) {
  board.invalid += 1;
}

function setCell(board, row, col, symbol) {
  if (!board.ready) {
    return { code: NO_INIT, previous: 0 };
  }
  if (row < 1 || row > 9 || col < 1 || col > 9 || symbol < 1 || symbol > 9) {
    noteInvalid(board);
    return { code: RANGE, previous: 0 };
  }
  const idx = indexOf(row, col);
  if (board.givens[idx]) {
    noteInvalid(board);
    return { code: GIVEN, previous: 0 };
  }
  if (hasConflict(board.cells, idx, symbol)) {
    noteInvalid(board);
    return { code: CONFLICT, previous: 0 };
  }
  const previous = board.cells[idx];
  board.cells[idx] = symbol;
  board.moves += 1;
  return { code: OK, previous };
}

function clearCell(board, row, col) {
  if (!board.ready) {
    return { code: NO_INIT, previous: 0 };
  }
  if (row < 1 || row > 9 || col < 1 || col > 9) {
    noteInvalid(board);
    return { code: RANGE, previous: 0 };
  }
  const idx = indexOf(row, col);
  if (board.givens[idx]) {
    noteInvalid(board);
    return { code: GIVEN, previous: 0 };
  }
  const previous = board.cells[idx];
  if (previous === 0) {
    noteInvalid(board);
    return { code: EMPTY, previous: 0 };
  }
  board.cells[idx] = 0;
  board.moves += 1;
  return { code: OK, previous };
}

function placeHint(board, row, col, symbol) {
  if (!board.ready) {
    return { code: NO_INIT, previous: 0 };
  }
  const idx = indexOf(row, col);
  if (board.givens[idx] || board.cells[idx] !== 0) {
    noteInvalid(board);
    return { code: CONFLICT, previous: 0 };
  }
  const previous = board.cells[idx];
  board.cells[idx] = symbol;
  board.moves += 1;
  board.hints += 1;
  return { code: OK, previous };
}

module.exports = {
  OK,
  NO_INIT,
  BAD_ARGS,
  RANGE,
  GIVEN,
  CONFLICT,
  EMPTY,
  COMPLETE,
  NO_SOLUTION,
  noteInvalid,
  setCell,
  clearCell,
  placeHint,
};
