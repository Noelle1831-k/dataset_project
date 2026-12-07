"use strict";

class HistoryEntry {
  constructor(kind, sid, previous) {
    this.kind = kind;
    this.sid = sid;
    this.previous = previous;
  }
}

class History {
  constructor(limit) {
    this.stack = [];
    this.limit = limit === undefined ? 1024 : limit;
  }

  clear() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  push(entry) {
    if (this.stack.length >= this.limit) {
      this.stack.shift();
    }
    this.stack.push(entry);
  }

  recordSpecies(sid, previous) {
    this.push(new HistoryEntry("SPECIES", sid, previous));
  }

  recordRun(rec) {
    this.push(new HistoryEntry("RUN", rec.runId, rec));
  }

  peek() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1];
  }

  pop() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack.pop();
  }

  undo(store) {
    const entry = this.pop();
    if (entry === null) {
      return null;
    }
    if (entry.kind === "RUN") {
      const removed = store.popRun();
      if (removed === null) {
        return null;
      }
      return "RUN";
    }
    if (entry.previous === null) {
      store.removeSpecies(entry.sid);
    } else {
      store.putSpecies(entry.previous);
    }
    return "SPECIES";
  }
}

module.exports = { HistoryEntry, History };
