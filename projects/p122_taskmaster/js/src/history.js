"use strict";

const MAX_HISTORY = 100;

class History {
  constructor() {
    this.frames = [];
  }

  size() {
    return this.frames.length;
  }

  clear() {
    this.frames = [];
  }

  record(snapshot) {
    const frame = snapshot.map((task) => task.clone());
    if (this.frames.length >= MAX_HISTORY) {
      this.frames.shift();
    }
    this.frames.push(frame);
  }

  undo() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  peekSize() {
    if (this.frames.length === 0) {
      return 0;
    }
    return this.frames[this.frames.length - 1].length;
  }
}

module.exports = { History, MAX_HISTORY };
