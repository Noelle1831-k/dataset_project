"use strict";

const { OPEN, WALL, STAR, EXIT, DIRS } = require("./parser");

const MAX_DIM = 60;
const UNREACHABLE = -1;

class Game {
  constructor() {
    this.inited = false;
    this.level = 1;
    this.rows = 0;
    this.cols = 0;
    this.pr = 0;
    this.pc = 0;
    this.score = 0;
    this.ticks = 0;
    this.moves = 0;
    this.blocked = 0;
    this.totTicks = 0;
    this.totMoves = 0;
    this.totBlocked = 0;
    this.totStars = 0;
    this.stars = 0;
    this.completed = false;
    this.grid = [];
  }

  index(r, c) {
    return r * this.cols + c;
  }

  inBounds(r, c) {
    return r >= 0 && c >= 0 && r < this.rows && c < this.cols;
  }

  cell(r, c) {
    if (!this.inBounds(r, c)) {
      return WALL;
    }
    return this.grid[this.index(r, c)];
  }

  put(r, c, kind) {
    if (this.inBounds(r, c)) {
      this.grid[this.index(r, c)] = kind;
    }
  }

  resetLevel(rows, cols) {
    this.rows = rows;
    this.cols = cols;
    this.grid = new Array(rows * cols).fill(OPEN);
    this.put(rows - 1, cols - 1, EXIT);
    this.pr = 0;
    this.pc = 0;
    this.ticks = 0;
    this.moves = 0;
    this.blocked = 0;
    this.stars = 0;
    this.completed = false;
  }

  countStars() {
    let total = 0;
    for (const kind of this.grid) {
      if (kind === STAR) {
        total += 1;
      }
    }
    return total;
  }

  exitPos() {
    for (let r = 0; r < this.rows; r += 1) {
      for (let c = 0; c < this.cols; c += 1) {
        if (this.grid[this.index(r, c)] === EXIT) {
          return [r, c];
        }
      }
    }
    return [-1, -1];
  }

  distances() {
    const field = new Array(this.rows * this.cols).fill(UNREACHABLE);
    field[this.index(this.pr, this.pc)] = 0;
    const queue = [[this.pr, this.pc]];
    let head = 0;
    while (head < queue.length) {
      const [r, c] = queue[head];
      head += 1;
      const base = field[this.index(r, c)];
      for (const key of Object.keys(DIRS)) {
        const dr = DIRS[key][0];
        const dc = DIRS[key][1];
        const nr = r + dr;
        const nc = c + dc;
        if (!this.inBounds(nr, nc)) {
          continue;
        }
        const pos = this.index(nr, nc);
        if (field[pos] !== UNREACHABLE || this.grid[pos] === WALL) {
          continue;
        }
        field[pos] = base + 1;
        queue.push([nr, nc]);
      }
    }
    return field;
  }
}

module.exports = { Game, MAX_DIM, UNREACHABLE };
