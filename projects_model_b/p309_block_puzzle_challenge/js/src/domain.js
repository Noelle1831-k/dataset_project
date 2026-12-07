"use strict";

const BOARD_SIZE = 8;
const POOL = ["A", "B", "C", "D", "E", "F"];
const SHAPES = {
  A: [[0, 0], [0, 1], [0, 2], [0, 3]],
  B: [[0, 0], [0, 1], [1, 0], [1, 1]],
  C: [[0, 0], [0, 1], [0, 2], [1, 1]],
  D: [[0, 0], [1, 0], [2, 0], [2, 1]],
  E: [[0, 0], [0, 1], [1, 1], [1, 2]],
  F: [[0, 0], [0, 1]],
};
const STATUSES = ["active", "complete", "stuck", "abandoned"];

function makeRun(id, level, target) {
  const cursor = (7 * id + 3 * level) % POOL.length;
  const hand = [];
  for (let index = 0; index < 3; index += 1) hand.push(POOL[(cursor + index) % POOL.length]);
  const board = [];
  for (let row = 0; row < BOARD_SIZE; row += 1) board.push(new Array(BOARD_SIZE).fill(0));
  const run = { id, level, target, score: 0, lines: 0, moves: 0, combo: 0,
    status: "active", hand, nextIndex: cursor + 3, board, moveScores: [] };
  assertValid(run);
  return run;
}

function assertValid(run) {
  if (run.level < 1 || run.level > 5) throw new Error("level");
  if (run.board.length !== BOARD_SIZE) throw new Error("board");
  if (run.score < 0 || run.lines < 0 || run.moves < 0) throw new Error("counter");
  if (run.hand.length !== 3) throw new Error("hand");
  return true;
}

function shapeCells(shape) {
  return SHAPES[shape];
}

function fits(run, shape, row, col) {
  for (const offset of shapeCells(shape)) {
    const r = row + offset[0];
    const c = col + offset[1];
    if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) return false;
    if (run.board[r][c] !== 0) return false;
  }
  return true;
}

function anyPlacement(run) {
  for (const shape of run.hand) {
    for (let row = 0; row < BOARD_SIZE; row += 1) {
      for (let col = 0; col < BOARD_SIZE; col += 1) {
        if (fits(run, shape, row, col)) return true;
      }
    }
  }
  return false;
}

function clearLines(run) {
  const rows = [];
  const cols = [];
  for (let row = 0; row < BOARD_SIZE; row += 1) {
    if (run.board[row].every((cell) => cell !== 0)) rows.push(row);
  }
  for (let col = 0; col < BOARD_SIZE; col += 1) {
    let full = true;
    for (let row = 0; row < BOARD_SIZE; row += 1) {
      if (run.board[row][col] === 0) { full = false; break; }
    }
    if (full) cols.push(col);
  }
  for (const row of rows) {
    for (let col = 0; col < BOARD_SIZE; col += 1) run.board[row][col] = 0;
  }
  for (const col of cols) {
    for (let row = 0; row < BOARD_SIZE; row += 1) run.board[row][col] = 0;
  }
  return rows.length + cols.length;
}

function advanceHand(run, slot) {
  run.hand.splice(slot, 1);
  run.hand.push(POOL[run.nextIndex % POOL.length]);
  run.nextIndex += 1;
  return run.hand;
}

module.exports = { BOARD_SIZE, POOL, SHAPES, STATUSES, makeRun, assertValid,
  shapeCells, fits, anyPlacement, clearLines, advanceHand };
