"use strict";

const MAX_DEPTH = 512;

class Action {
  constructor(kind, ident, item, field, oldValue) {
    this.kind = kind;
    this.id = ident;
    this.item = item === undefined ? null : item;
    this.field = field === undefined ? null : field;
    this.oldValue = oldValue === undefined ? 0 : oldValue;
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  push(action) {
    while (this.entries.length >= MAX_DEPTH) {
      this.entries.shift();
    }
    this.entries.push(action);
    return this.entries.length;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  size() {
    return this.entries.length;
  }

  clear() {
    this.entries = [];
  }
}

function undoLast(store, hist) {
  const action = hist.pop();
  if (action === null) {
    return "ERR NO_HISTORY";
  }
  if (action.kind === "add") {
    store.remove(action.id);
  } else if (action.kind === "update") {
    const item = store.get(action.id);
    if (item !== null) {
      item.setField(action.field, action.oldValue);
    }
  } else if (action.kind === "del") {
    store.put(action.item.clone());
  } else {
    return "ERR NO_HISTORY";
  }
  return "OK UNDO " + action.id;
}

module.exports = { Action, History, undoLast, MAX_DEPTH };
