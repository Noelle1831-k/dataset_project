"use strict";

const { Board, STATUS_ACTIVE } = require("./domain");

function createRepository() {
  return {
    board: null,
    movesLeft: 0,
    target: 0,
    score: 0,
    cleared: 0,
    maxCombo: 0,
    status: STATUS_ACTIVE,

    reset(size, colors, moves, target, seed) {
      this.board = new Board(size, colors, seed);
      this.movesLeft = moves;
      this.target = target;
      this.score = 0;
      this.cleared = 0;
      this.maxCombo = 0;
      this.status = STATUS_ACTIVE;
    },

    hasGame() {
      return this.board !== null;
    },

    inBounds(row, col) {
      return row >= 0 && row < this.board.size && col >= 0 && col < this.board.size;
    },

    adjacent(r1, c1, r2, c2) {
      return Math.abs(r1 - r2) + Math.abs(c1 - c2) === 1;
    },

    adoptBoard(board) {
      this.board = board;
    },

    snapshot() {
      return {
        grid: this.board.grid.slice(),
        rngState: this.board.rng.state,
        size: this.board.size,
        colors: this.board.colors,
        movesLeft: this.movesLeft,
        target: this.target,
        score: this.score,
        cleared: this.cleared,
        maxCombo: this.maxCombo,
        status: this.status,
      };
    },

    restore(state) {
      this.board = Board.fromState(state.size, state.colors, state.rngState, state.grid);
      this.movesLeft = state.movesLeft;
      this.target = state.target;
      this.score = state.score;
      this.cleared = state.cleared;
      this.maxCombo = state.maxCombo;
      this.status = state.status;
    },

    colorCounts() {
      const counts = new Array(this.board.colors).fill(0);
      for (const value of this.board.grid) {
        counts[value] += 1;
      }
      return counts;
    },

    cellsForColor(color) {
      const cells = [];
      for (let row = 0; row < this.board.size; row += 1) {
        for (let col = 0; col < this.board.size; col += 1) {
          if (this.board.grid[row * this.board.size + col] === color) {
            cells.push([row, col]);
          }
        }
      }
      return cells;
    },

    summaryState() {
      return {
        status: this.status,
        size: this.board.size,
        colors: this.board.colors,
        movesLeft: this.movesLeft,
        score: this.score,
        cleared: this.cleared,
        target: this.target,
      };
    },
  };
}

module.exports = { createRepository };
