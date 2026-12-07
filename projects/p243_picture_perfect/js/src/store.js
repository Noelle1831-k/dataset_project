"use strict";

class Piece {
  constructor(pid, trow, tcol, base, tone) {
    this.pid = pid;
    this.trow = trow;
    this.tcol = tcol;
    this.base = base;
    this.rot = base;
    this.tone = tone;
    this.pr = -1;
    this.pc = -1;
  }

  snapshot() {
    return [this.pid, this.trow, this.tcol, this.base,
      this.rot, this.tone, this.pr, this.pc];
  }
}

class Store {
  constructor() {
    this.reset();
  }

  reset() {
    this.rows = 0;
    this.cols = 0;
    this.initialized = false;
    this.pieces = new Map();
    this.slots = new Map();
    this.history = [];
    this.initCount = 0;
  }

  capacity() {
    return this.rows * this.cols;
  }

  slotKey(row, col) {
    return row * 64 + col;
  }

  occupant(row, col) {
    const id = this.slots.get(this.slotKey(row, col));
    return id === undefined ? null : id;
  }

  isFree(row, col) {
    return !this.slots.has(this.slotKey(row, col));
  }

  inBounds(row, col) {
    return row >= 0 && row < this.rows && col >= 0 && col < this.cols;
  }

  attach(piece) {
    this.pieces.set(piece.pid, piece);
  }

  detach(pid) {
    const piece = this.pieces.get(pid);
    if (piece === undefined) {
      return null;
    }
    if (piece.pr >= 0) {
      this.slots.delete(this.slotKey(piece.pr, piece.pc));
      piece.pr = -1;
      piece.pc = -1;
    }
    this.pieces.delete(pid);
    return piece;
  }

  placeAt(piece, row, col) {
    this.slots.set(this.slotKey(row, col), piece.pid);
    piece.pr = row;
    piece.pc = col;
  }

  unplace(piece) {
    if (piece.pr >= 0) {
      this.slots.delete(this.slotKey(piece.pr, piece.pc));
      piece.pr = -1;
      piece.pc = -1;
    }
  }

  restorePiece(snap) {
    const piece = new Piece(snap[0], snap[1], snap[2], snap[3], snap[5]);
    piece.rot = snap[4];
    this.attach(piece);
    if (snap[6] >= 0 && this.isFree(snap[6], snap[7])) {
      this.placeAt(piece, snap[6], snap[7]);
    }
    return piece;
  }
}

module.exports = { Piece, Store };
