"use strict";

const COLOR_COUNT = 5;

function Game(rows, cols, moves, level, seed) {
  this.rows = rows;
  this.cols = cols;
  this.moves = moves;
  this.level = level;
  this.seed = seed;
  this.target = 200 + level * 100;
  this.board = [];
  this.score = 0;
  this.totalCleared = 0;
  this.maxCombo = 0;
  this.status = "ACTIVE";
  this.validSwaps = 0;
  this.invalidSwaps = 0;
  this.colorCounts = [0, 0, 0, 0, 0];
  this.fillId = 0;
  this.snapshots = [];
  this.cascades = [];
}

function createGame(rows, cols, moves, level, seed) {
  const game = new Game(rows, cols, moves, level, seed);
  let state = (seed * 131 + level * 17 + 24601) % 32768;
  for (let r = 0; r < rows; r += 1) {
    const row = [];
    for (let c = 0; c < cols; c += 1) {
      state = (state * 1103 + 12345) % 32768;
      let color = state % COLOR_COUNT;
      let attempts = 0;
      while (attempts < 5) {
        const horizontal = c >= 2 && row[c - 1] === color && row[c - 2] === color;
        const vertical = r >= 2 && game.board[r - 1][c] === color &&
          game.board[r - 2][c] === color;
        if (!horizontal && !vertical) {
          break;
        }
        color = (color + 1) % COLOR_COUNT;
        attempts += 1;
      }
      row.push(color);
    }
    game.board.push(row);
  }
  return game;
}

function inBounds(game, r, c) {
  return r >= 0 && r < game.rows && c >= 0 && c < game.cols;
}

function getCell(game, r, c) {
  return game.board[r][c];
}

function setCell(game, r, c, color) {
  game.board[r][c] = color;
}

function isActive(game) {
  return game.status === "ACTIVE";
}

function statusText(game) {
  if (game.status === "WON") {
    return "WON";
  }
  if (game.status === "LOST") {
    return "LOST";
  }
  return "ACTIVE";
}

module.exports = {
  COLOR_COUNT,
  createGame,
  inBounds,
  getCell,
  setCell,
  isActive,
  statusText
};
