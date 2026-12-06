"use strict";

const STACK_LIMIT = 500;

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(kind, trip) {
    this.entries.push({ kind, snapshot: { ...trip } });
    if (this.entries.length > STACK_LIMIT) {
      const extra = this.entries.length - STACK_LIMIT;
      this.entries.splice(0, extra);
    }
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  undo(store) {
    const entry = this.pop();
    if (entry === null) {
      return { id: null, error: "ERR EMPTY" };
    }
    const snapshot = entry.snapshot;
    if (entry.kind === "ADD") {
      store.remove(snapshot.id);
      return { id: snapshot.id, error: null };
    }
    store.put({ ...snapshot });
    return { id: snapshot.id, error: null };
  }

  clear() {
    this.entries = [];
  }
}

module.exports = { History, STACK_LIMIT };
