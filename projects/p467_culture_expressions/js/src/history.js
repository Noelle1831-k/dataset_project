"use strict";

const MAX_HISTORY = 100;

class Action {
  constructor(op, before, after) {
    this.op = op;
    this.before = before;
    this.after = after;
  }

  identifier() {
    if (this.before !== null) {
      return this.before.id;
    }
    return this.after.id;
  }
}

class History {
  constructor() {
    this.actions = [];
  }

  record(op, before, after) {
    if (this.actions.length >= MAX_HISTORY) {
      this.actions.shift();
    }
    this.actions.push(new Action(op, before, after));
  }

  undo(store) {
    if (this.actions.length === 0) {
      return null;
    }
    const action = this.actions.pop();
    if (action.op === "add") {
      store.remove(action.after.id);
    } else if (action.op === "remove") {
      store.add(action.before);
    } else {
      store.replace(action.before);
    }
    return [action.op, action.identifier()];
  }
}

module.exports = { MAX_HISTORY, Action, History };
