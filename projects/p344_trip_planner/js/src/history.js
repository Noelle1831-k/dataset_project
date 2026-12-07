"use strict";

const MAX_HISTORY = 500;

class History {
  constructor() {
    this.actions = [];
  }

  record(op, before, after) {
    if (this.actions.length >= MAX_HISTORY) {
      this.actions.shift();
    }
    this.actions.push({ op, before, after });
  }

  empty() {
    return this.actions.length === 0;
  }

  undo(store) {
    if (this.empty()) {
      return ["ERR EMPTY_HISTORY"];
    }
    const action = this.actions.pop();
    if (action.op === "ADD") {
      if (action.after !== null) {
        store.remove(action.after.rid);
      }
      return ["OK UNDO ADD " + action.after.rid];
    }
    if (action.op === "DEL") {
      if (action.before !== null && store.get(action.before.rid) === undefined) {
        store.insert(action.before.copy());
      }
      return ["OK UNDO DEL " + action.before.rid];
    }
    if (action.before !== null) {
      store.insert(action.before.copy());
      return ["OK UNDO UPDATE " + action.before.rid];
    }
    return ["ERR EMPTY_HISTORY"];
  }
}

module.exports = { MAX_HISTORY, History };
