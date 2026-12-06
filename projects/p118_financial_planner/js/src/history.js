"use strict";
const MAX_HISTORY = 64;

class History {
  constructor() {
    this.frames = [];
  }

  record(state) {
    const txns = state.txns.map((txn) => ({ ...txn }));
    const budgets = state.budgets.map((budget) => ({ ...budget }));
    if (this.frames.length >= MAX_HISTORY) {
      this.frames.shift();
    }
    this.frames.push({ txns, budgets });
  }

  depth() {
    return this.frames.length;
  }

  undo(state) {
    if (this.frames.length === 0) {
      return null;
    }
    const frame = this.frames.pop();
    state.txns = frame.txns;
    state.budgets = frame.budgets;
    return this.depth();
  }
}

module.exports = { History, MAX_HISTORY };
