"use strict";

const { MAX_HISTORY } = require("./store");

function cloneState(state) {
  return JSON.parse(JSON.stringify(state));
}

class History {
  constructor() {
    this.frames = [];
  }

  clear() {
    this.frames = [];
  }

  record(state) {
    if (this.frames.length >= MAX_HISTORY) {
      this.frames.shift();
    }
    this.frames.push(cloneState(state));
  }

  undo() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  size() {
    return this.frames.length;
  }
}

module.exports = { History, cloneState };
