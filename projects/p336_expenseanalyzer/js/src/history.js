"use strict";

const MAX_HISTORY = 100;

class History {
  constructor(capacity) {
    this.capacity = capacity || MAX_HISTORY;
    this.frames = [];
  }

  push(snap) {
    if (this.frames.length >= this.capacity) {
      this.frames.shift();
    }
    this.frames.push(snap);
    return this.frames.length;
  }

  pop() {
    if (this.frames.length === 0) {
      return undefined;
    }
    return this.frames.pop();
  }

  depth() {
    return this.frames.length;
  }

  clear() {
    this.frames = [];
  }

  peek() {
    if (this.frames.length === 0) {
      return undefined;
    }
    return this.frames[this.frames.length - 1];
  }
}

module.exports = { MAX_HISTORY, History };
