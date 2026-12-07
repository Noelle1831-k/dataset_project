"use strict";

const { MAX_HISTORY } = require("./store");

class History {
  constructor() {
    this.stack = [];
    this.labels = [];
  }

  depth() {
    return this.stack.length;
  }

  push(store, label) {
    this.stack.push(store.clone());
    this.labels.push(label);
    if (this.stack.length > MAX_HISTORY) {
      this.stack.shift();
      this.labels.shift();
    }
    return this.stack.length;
  }

  undo(current) {
    if (this.stack.length === 0) {
      return null;
    }
    const restored = this.stack.pop();
    if (this.labels.length > 0) {
      this.labels.pop();
    }
    if (restored === null || restored === undefined) {
      return current.clone();
    }
    return restored;
  }

  last_label() {
    if (this.labels.length === 0) {
      return "-";
    }
    return this.labels[this.labels.length - 1];
  }

  reset() {
    this.stack = [];
    this.labels = [];
  }
}

module.exports = { History };
