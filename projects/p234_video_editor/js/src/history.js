"use strict";

const MAX_HISTORY = 100;

class History {
  constructor() {
    this.items = [];
  }

  size() {
    return this.items.length;
  }

  record(store, action) {
    if (this.items.length >= MAX_HISTORY) {
      this.items.shift();
    }
    this.items.push({ action, snapshot: store.clone() });
  }

  discardLast() {
    if (this.items.length === 0) {
      return false;
    }
    this.items.pop();
    return true;
  }

  undo(store) {
    if (this.items.length === 0) {
      return null;
    }
    const entry = this.items.pop();
    store.replaceWith(entry.snapshot);
    return entry.action;
  }

  clear() {
    this.items = [];
  }

  lastAction() {
    return this.items.length === 0 ? "-" : this.items[this.items.length - 1].action;
  }
}

module.exports = { MAX_HISTORY, History };
