"use strict";

const MAX_HISTORY = 200;

class History {
  constructor() {
    this.stack = [];
    this.recorded = 0;
  }

  push(cells) {
    this.stack.push(cells.slice());
    this.recorded += 1;
    while (this.stack.length > MAX_HISTORY) {
      this.stack.shift();
    }
    return this.depth();
  }

  depth() {
    return this.stack.length;
  }

  undo(canvas, steps) {
    if (canvas === null) {
      return "NOINIT";
    }
    if (steps <= 0) {
      return "VALUE";
    }
    if (steps > this.stack.length) {
      return "UNDO";
    }
    const target = this.stack[this.stack.length - steps];
    if (!canvas.fillFrom(target)) {
      return "UNDO";
    }
    for (let i = 0; i < steps; i += 1) {
      this.stack.pop();
    }
    return null;
  }

  clear() {
    this.stack = [];
  }
}

module.exports = { MAX_HISTORY, History };
