"use strict";

class History {
  constructor(limit) {
    this.limit = limit;
    this.frames = [];
  }

  push(snapshot) {
    if (this.frames.length >= this.limit) {
      this.frames.shift();
    }
    this.frames.push(snapshot);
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
}

function record(history, store) {
  history.push(store.snapshot());
}

function rollback(history, store) {
  const snapshot = history.pop();
  if (snapshot === undefined) {
    return false;
  }
  store.restore(snapshot);
  return true;
}

module.exports = { History, record, rollback };
