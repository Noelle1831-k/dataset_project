"use strict";

const MAX_N = 9;

function inBounds(game, row, col) {
  return row >= 0 && row < game.n && col >= 0 && col < game.n;
}

function placementRun(board, row, col, value) {
  const cells = board[row];
  if (col >= 2 && cells[col - 1] === value && cells[col - 2] === value) {
    return true;
  }
  if (
    row >= 2 &&
    board[row - 1][col] === value &&
    board[row - 2][col] === value
  ) {
    return true;
  }
  return false;
}

function createGame(n, colors, moves, target) {
  const board = [];
  for (let row = 0; row < n; row += 1) {
    const cells = [];
    board.push(cells);
    for (let col = 0; col < n; col += 1) {
      let value = (row * 17 + col * 31 + row * col * 7 + 5) % colors;
      let guard = 0;
      while (guard < colors && placementRun(board, row, col, value)) {
        value = (value + 1) % colors;
        guard += 1;
      }
      cells.push(value);
    }
  }
  return {
    initialized: true,
    n,
    colors,
    board,
    score: 0,
    moves,
    target,
    level: 1,
    cleared: 0,
    movesUsed: 0,
    refillState: 20260101,
    lastCombo: 0,
    gameOver: false,
    history: [],
  };
}

function snapshot(game) {
  const board = game.board.map((cells) => cells.slice());
  return {
    board,
    score: game.score,
    moves: game.moves,
    target: game.target,
    level: game.level,
    cleared: game.cleared,
    movesUsed: game.movesUsed,
    refillState: game.refillState,
    lastCombo: game.lastCombo,
    gameOver: game.gameOver,
  };
}

function restore(game, saved) {
  game.board = saved.board.map((cells) => cells.slice());
  game.score = saved.score;
  game.moves = saved.moves;
  game.target = saved.target;
  game.level = saved.level;
  game.cleared = saved.cleared;
  game.movesUsed = saved.movesUsed;
  game.refillState = saved.refillState;
  game.lastCombo = saved.lastCombo;
  game.gameOver = saved.gameOver;
}

module.exports = { MAX_N, inBounds, createGame, snapshot, restore };
