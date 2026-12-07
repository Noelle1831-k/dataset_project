"use strict";

const MIN_DIM = 1;
const MAX_DIM = 6;

function dimsOk(rows, cols) {
  if (rows < MIN_DIM || rows > MAX_DIM) {
    return false;
  }
  if (cols < MIN_DIM || cols > MAX_DIM) {
    return false;
  }
  return true;
}

class Board {
  constructor() {
    this.rows = 0;
    this.cols = 0;
    this.active = false;
    this.cells = [];
  }

  init(rows, cols) {
    this.rows = rows;
    this.cols = cols;
    this.active = true;
    this.cells = [];
    for (let r = 0; r < rows; r += 1) {
      const row = [];
      for (let c = 0; c < cols; c += 1) {
        row.push(0);
      }
      this.cells.push(row);
    }
  }

  inside(r, c) {
    return r >= 0 && r < this.rows && c >= 0 && c < this.cols;
  }

  get(r, c) {
    if (!this.inside(r, c)) {
      return -1;
    }
    return this.cells[r][c];
  }

  put(r, c, value) {
    this.cells[r][c] = value === 0 ? 0 : 1;
  }

  toggle(r, c) {
    this.cells[r][c] = 1 - this.cells[r][c];
  }

  press(r, c) {
    const dr = [0, -1, 1, 0, 0];
    const dc = [0, 0, 0, -1, 1];
    for (let k = 0; k < 5; k += 1) {
      const nr = r + dr[k];
      const nc = c + dc[k];
      if (this.inside(nr, nc)) {
        this.toggle(nr, nc);
      }
    }
  }

  onCount() {
    let total = 0;
    for (let r = 0; r < this.rows; r += 1) {
      for (let c = 0; c < this.cols; c += 1) {
        total += this.cells[r][c];
      }
    }
    return total;
  }

  copyCells() {
    const grid = [];
    for (let r = 0; r < this.rows; r += 1) {
      grid.push(this.cells[r].slice());
    }
    return grid;
  }
}

module.exports = { MIN_DIM, MAX_DIM, dimsOk, Board };
