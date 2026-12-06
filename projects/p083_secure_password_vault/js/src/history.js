"use strict";

const HISTORY_LIMIT = 800;

class Action {
  constructor(kind, eid, snap) {
    this.kind = kind;
    this.eid = eid;
    this.snap = snap === undefined ? null : snap;
  }
}

class History {
  constructor() {
    this.actions = [];
  }

  push(kind, eid, snap) {
    this.actions.push(new Action(kind, eid, snap));
    if (this.actions.length > HISTORY_LIMIT) {
      this.actions.shift();
    }
  }

  pop() {
    if (this.actions.length === 0) {
      return null;
    }
    return this.actions.pop();
  }

  depth() {
    return this.actions.length;
  }
}

function undo(store, history) {
  const action = history.pop();
  if (action === null) {
    return ["ERR NOHIST"];
  }
  if (action.kind === "ADD") {
    store.dropEntry(action.eid);
  } else if (action.kind === "DEL") {
    if (action.snap !== null) {
      store.restoreEntry(action.snap);
    }
  } else {
    const entry = store.findEntry(action.eid);
    if (entry === undefined) {
      return ["ERR NOID"];
    }
    const snap = action.snap;
    entry.password = snap[3];
    entry.score = snap[4];
    entry.grade = snap[5];
  }
  return ["OK UNDO " + action.kind + " " + action.eid];
}

module.exports = { Action, History, undo, HISTORY_LIMIT };
