"use strict";

class History {
  constructor() {
    this.stack = [];
  }

  record(entry) {
    this.stack.push(entry);
  }

  depth() {
    return this.stack.length;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return ["ERR NO_UNDO"];
    }
    const entry = this.stack.pop();
    const op = entry.op;
    const wid = entry.id;
    if (op === "ADD") {
      store.remove(wid);
      return ["OK UNDO ADD " + wid];
    }
    if (op === "UPDATE") {
      const rec = store.get(wid);
      if (rec !== undefined) {
        rec.score = entry.old;
      }
      return ["OK UNDO UPDATE " + wid];
    }
    if (op === "DEL") {
      store.put(entry.rec);
      return ["OK UNDO DEL " + wid];
    }
    return ["ERR NO_UNDO"];
  }
}

module.exports = { History };
