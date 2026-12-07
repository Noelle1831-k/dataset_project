"use strict";

const { UNDO_CAP } = require("./store");

class History {
  constructor(cap = UNDO_CAP) {
    this.cap = cap;
    this.frames = [];
  }

  push(canvas) {
    if (canvas === null || canvas === undefined) {
      return;
    }
    this.frames.push({
      width: canvas.width,
      height: canvas.height,
      grid: canvas.copyGrid(),
    });
    while (this.frames.length > this.cap) {
      this.frames.shift();
    }
  }

  depth() {
    return this.frames.length;
  }

  undo(canvas, steps) {
    let restored = 0;
    while (restored < steps) {
      if (this.frames.length === 0) {
        break;
      }
      const frame = this.frames.pop();
      canvas.load(frame.grid, frame.width, frame.height);
      restored += 1;
    }
    return restored;
  }

  clear() {
    this.frames = [];
  }
}

module.exports = { History };
