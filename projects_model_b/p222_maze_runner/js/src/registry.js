"use strict";

const domain = require("./domain");

function createRegistry() {
  return {
    ready: false,
    level: 0,
    rows: 0,
    cols: 0,
    grid: [],
    wallTotal: 0,
    starTotal: 0,
    remaining: [],
    row: 0,
    col: 0,
    steps: 0,
    stars: 0,
    finished: false,
    moves: 0,
    collects: 0,
    undos: 0,
    collectedDistances: [],

    reset(level, rows, cols) {
      this.ready = true;
      this.level = level;
      this.rows = rows;
      this.cols = cols;
      this.grid = domain.buildGrid(level, rows, cols);
      this.wallTotal = 0;
      this.remaining = [];
      for (let row = 0; row < rows; row += 1) {
        for (let col = 0; col < cols; col += 1) {
          const kind = this.grid[row][col];
          if (kind === domain.WALL) {
            this.wallTotal += 1;
          } else if (kind === domain.STAR) {
            this.remaining.push([row, col]);
          }
        }
      }
      this.starTotal = this.remaining.length;
      this.row = 0;
      this.col = 0;
      this.steps = 0;
      this.stars = 0;
      this.finished = false;
      this.moves = 0;
      this.collects = 0;
      this.undos = 0;
      this.collectedDistances = [];
    },

    isWall(row, col) {
      if (!this.ready || !domain.inBounds(this.rows, this.cols, row, col)) {
        return false;
      }
      return this.grid[row][col] === domain.WALL;
    },

    hasStar(row, col) {
      return this.remaining.some((cell) => cell[0] === row && cell[1] === col);
    },

    takeStar(row, col) {
      const index = this.remaining.findIndex(
        (cell) => cell[0] === row && cell[1] === col);
      if (index < 0) {
        return false;
      }
      this.remaining.splice(index, 1);
      return true;
    },

    putStar(row, col) {
      if (!this.hasStar(row, col)) {
        this.remaining.push([row, col]);
      }
      this.remaining.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    },
  };
}

module.exports = { createRegistry };
