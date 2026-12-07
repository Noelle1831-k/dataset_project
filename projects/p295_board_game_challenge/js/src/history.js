"use strict";

const { cloneState, restoreState } = require("./store");

const HISTORY_CAP = 256;

class History {
  constructor() {
    this.frames = [];
  }

  clear() {
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  push(board) {
    if (this.depth() >= HISTORY_CAP) {
      this.frames.shift();
    }
    this.frames.push(cloneState(board));
    return true;
  }

  pop() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  undo(board) {
    const snap = this.pop();
    if (snap === null) {
      return "ERR UNDO_EMPTY";
    }
    restoreState(board, snap);
    board.undos = snap.undos + 1;
    return "OK UNDO " + board.turn + " " + board.energy + " " + board.score;
  }
}

module.exports = { History, HISTORY_CAP };
