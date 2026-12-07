"use strict";

// Domain entities, status constants and integer scoring invariants.
const STATUS_ACTIVE = "active";
const STATUS_COMPLETE = "complete";
const DIFFICULTIES = Object.freeze([1, 2, 3, 4, 5]);
const MIN_PIECES = 4;
const MAX_PIECES = 1000;

function makeBoard(boardId, difficulty, pieces) {
  const validDifficulty = DIFFICULTIES.includes(difficulty);
  const validPieces = pieces >= MIN_PIECES && pieces <= MAX_PIECES;
  if (!validDifficulty || !validPieces) throw new RangeError("RANGE");
  return {
    id: boardId,
    difficulty,
    pieces,
    placed: 0,
    moves: 0,
    elapsed: 0,
    hints: 0,
  };
}

function boardStatus(board) {
  return board.placed >= board.pieces ? STATUS_COMPLETE : STATUS_ACTIVE;
}

function isComplete(board) {
  return boardStatus(board) === STATUS_COMPLETE;
}

function boardScore(board) {
  if (!isComplete(board)) return 0;
  const base = board.pieces * 100 + board.difficulty * 50;
  const penalty = board.elapsed * 2 + board.moves * 3 + board.hints * 25;
  return Math.max(0, base - penalty);
}

function boardProgressBp(board) {
  if (board.pieces <= 0) return 0;
  return Math.floor((board.placed * 10000) / board.pieces);
}

function cloneBoard(board) {
  return {
    id: board.id,
    difficulty: board.difficulty,
    pieces: board.pieces,
    placed: board.placed,
    moves: board.moves,
    elapsed: board.elapsed,
    hints: board.hints,
  };
}

module.exports = {
  STATUS_ACTIVE,
  STATUS_COMPLETE,
  DIFFICULTIES,
  MIN_PIECES,
  MAX_PIECES,
  makeBoard,
  boardStatus,
  isComplete,
  boardScore,
  boardProgressBp,
  cloneBoard,
};
