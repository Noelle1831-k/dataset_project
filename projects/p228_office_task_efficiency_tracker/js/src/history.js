"use strict";

const MAX_HISTORY = 128;

class History {
  constructor() {
    this.frames = [];
    this.undos = 0;
  }

  depth() {
    return this.frames.length;
  }

  record(storeObj) {
    const frame = storeObj.snapshot();
    this.frames.push(frame);
    if (this.frames.length > MAX_HISTORY) {
      this.frames.shift();
    }
    return this.frames.length;
  }

  discard() {
    if (this.frames.length > 0) {
      this.frames.pop();
    }
  }

  undo(storeObj) {
    if (this.frames.length === 0) {
      return null;
    }
    const frame = this.frames.pop();
    storeObj.restore(frame);
    this.undos += 1;
    return this.frames.length;
  }

  reset() {
    this.frames = [];
    this.undos = 0;
  }
}

module.exports = { MAX_HISTORY, History };
