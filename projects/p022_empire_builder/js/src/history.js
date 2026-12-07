"use strict";

const store = require("./store");

const MAX_DEPTH = 20;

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

  push(emp) {
    this.frames.push(store.capture(emp));
    while (this.frames.length > MAX_DEPTH) {
      this.frames.shift();
    }
  }

  undo(emp) {
    if (this.frames.length === 0) {
      return null;
    }
    const snap = this.frames.pop();
    store.restore(emp, snap);
    return this.frames.length;
  }

  lastTurn() {
    if (this.frames.length === 0) {
      return -1;
    }
    return this.frames[this.frames.length - 1].turn;
  }
}

module.exports = { History, MAX_DEPTH };
