"use strict";

class History {
  constructor(limit = 256) {
    this.limit = limit;
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  record(operation, snapshot) {
    if (this.stack.length >= this.limit) {
      this.stack.shift();
    }
    this.stack.push({ operation, snapshot });
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    const pid = entry.snapshot[0];
    if (entry.operation === "ADD") {
      store.remove(pid);
    } else if (entry.operation === "UPDATE") {
      store.replace(entry.snapshot);
    } else if (entry.operation === "DELETE") {
      store.restore(entry.snapshot);
    } else {
      return null;
    }
    return { operation: entry.operation, pid };
  }
}

function performUndo(store, undoStack) {
  const result = undoStack.undo(store);
  if (result === null) {
    return "ERR EMPTY";
  }
  return "OK UNDO " + result.operation + " " + result.pid;
}

module.exports = { History, performUndo };
