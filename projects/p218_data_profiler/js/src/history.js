"use strict";

const MAX_HISTORY = 5000;

class History {
  constructor() {
    this.stack = [];
  }

  record(kind, snapshot) {
    if (this.stack.length >= MAX_HISTORY) {
      this.stack.shift();
    }
    this.stack.push({ kind, snapshot: snapshot.copy() });
  }

  undo(store) {
    if (!this.stack.length) {
      return null;
    }
    const entry = this.stack.pop();
    if (entry.kind === "create") {
      store.remove(entry.snapshot.id);
    } else if (entry.kind === "delete") {
      store.insert(entry.snapshot.copy());
    } else {
      store.rows.set(entry.snapshot.id, entry.snapshot.copy());
    }
    return entry;
  }
}

function applyUndo(store, history) {
  const entry = history.undo(store);
  if (entry === null) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + entry.kind.toUpperCase() + " " + String(entry.snapshot.id);
}

module.exports = { MAX_HISTORY, History, applyUndo };
