"use strict";

const MAX_HISTORY = 100;

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  record(state, label) {
    if (this.entries.length >= MAX_HISTORY) {
      this.entries.shift();
    }
    this.entries.push({ label: label, state: state.clone() });
  }

  undo(state) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    state.restore(entry.state);
    return entry.label;
  }

  size() {
    return this.entries.length;
  }
}

module.exports = { MAX_HISTORY, History };
