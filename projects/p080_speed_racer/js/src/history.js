"use strict";

// Bounded undo stack that stores full pre-mutation snapshots.

const MAX_UNDO = 400;

class History {
  constructor() {
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  push(state) {
    if (this.frames.length >= MAX_UNDO) {
      this.frames.shift();
    }
    this.frames.push(state.clone());
  }

  drop() {
    if (this.frames.length > 0) {
      this.frames.pop();
    }
  }

  undo(state) {
    if (this.frames.length === 0) {
      return false;
    }
    const frame = this.frames.pop();
    state.restore(frame);
    return true;
  }

  clear() {
    this.frames = [];
  }
}

module.exports = { MAX_UNDO, History };
