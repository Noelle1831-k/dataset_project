"use strict";

const EMPTY_ID = 0;

class Piece {
  constructor(pid, homeR, homeC) {
    this.pid = pid;
    this.homeR = homeR;
    this.homeC = homeC;
    this.rot = 0;
    this.placed = -1;
    this.locked = 0;
  }

  isCorrect() {
    if (this.placed < 0) {
      return false;
    }
    return this.rot === 0;
  }

  atHome(rows, cols) {
    if (this.placed < 0) {
      return false;
    }
    return this.placed === this.homeR * cols + this.homeC;
  }
}

class Board {
  constructor(rows, cols) {
    this.rows = rows;
    this.cols = cols;
    this.total = rows * cols;
    this.slots = new Array(this.total).fill(EMPTY_ID);
    this.pieces = [];
    this.build();
  }

  build() {
    let pid = 1;
    let row = 0;
    while (row < this.rows) {
      let col = 0;
      while (col < this.cols) {
        this.pieces.push(new Piece(pid, row, col));
        pid += 1;
        col += 1;
      }
      row += 1;
    }
  }

  indexOf(row, col) {
    if (row < 0 || col < 0) {
      return -1;
    }
    if (row >= this.rows || col >= this.cols) {
      return -1;
    }
    return row * this.cols + col;
  }

  getPiece(pid) {
    if (pid < 1 || pid > this.total) {
      return null;
    }
    return this.pieces[pid - 1];
  }

  slotOwner(row, col) {
    const idx = this.indexOf(row, col);
    if (idx < 0) {
      return 0;
    }
    return this.slots[idx];
  }

  isEmptySlot(row, col) {
    return this.slotOwner(row, col) === EMPTY_ID;
  }

  placedCount() {
    let count = 0;
    for (let i = 0; i < this.pieces.length; i += 1) {
      if (this.pieces[i].placed >= 0) {
        count += 1;
      }
    }
    return count;
  }

  correctCount() {
    let count = 0;
    for (let i = 0; i < this.pieces.length; i += 1) {
      if (this.pieces[i].isCorrect()) {
        count += 1;
      }
    }
    return count;
  }

  rotationSum() {
    let total = 0;
    for (let i = 0; i < this.pieces.length; i += 1) {
      total += this.pieces[i].rot;
    }
    return total;
  }

  detach(pid) {
    const piece = this.getPiece(pid);
    if (piece === null) {
      return false;
    }
    if (piece.placed >= 0) {
      this.slots[piece.placed] = EMPTY_ID;
      piece.placed = -1;
    }
    return true;
  }

  attach(pid, row, col) {
    const piece = this.getPiece(pid);
    const idx = this.indexOf(row, col);
    if (piece === null || idx < 0) {
      return false;
    }
    this.detach(pid);
    piece.placed = idx;
    this.slots[idx] = pid;
    return true;
  }
}

module.exports = { EMPTY_ID, Piece, Board };
