const store = require("./store");

const MAX_HISTORY = store.MAX_HISTORY;

class History {
  constructor() {
    this.stack = [];
  }

  push(state) {
    this.stack.push(state.snapshot());
    if (this.stack.length > MAX_HISTORY) {
      this.stack.shift();
    }
  }

  undo(state) {
    if (this.stack.length === 0) {
      return false;
    }
    const snapshot = this.stack.pop();
    state.restore(snapshot);
    return true;
  }

  depth() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }
}

function undoCommand(state, hist, req) {
  if (!req.arity(1)) {
    return "ERR SYNTAX";
  }
  if (!hist.undo(state)) {
    return "ERR EMPTY_HISTORY";
  }
  return "OK UNDO " + hist.depth();
}

module.exports = { History, undoCommand, MAX_HISTORY };
