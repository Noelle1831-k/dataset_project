"use strict";

class History {
  constructor() {
    this.entries = [];
  }

  size() {
    return this.entries.length;
  }

  recordCreate(ident) {
    this.entries.push({ kind: "CREATE", ident: ident, before: null });
  }

  recordChange(threat) {
    this.entries.push({ kind: "CHANGE", ident: threat.ident, before: threat.copy() });
  }

  canUndo(count) {
    return count >= 1 && this.entries.length >= count;
  }

  undo(store, count) {
    if (!this.canUndo(count)) {
      return false;
    }
    let done = 0;
    while (done < count && this.entries.length > 0) {
      const entry = this.entries.pop();
      if (entry.kind === "CREATE") {
        store.drop(entry.ident);
      } else {
        store.restore(entry.before);
      }
      done += 1;
    }
    return true;
  }

  clear() {
    this.entries = [];
  }
}

module.exports = { History };
