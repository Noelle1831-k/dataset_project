"use strict";

const storeModule = require("./store");

class History {
  constructor() {
    this.stack = [];
  }

  push(snapshot) {
    this.stack.push(snapshot);
    while (this.stack.length > storeModule.HISTORY_DEPTH) {
      this.stack.shift();
    }
  }

  record(store) {
    this.push(store.snapshot());
  }

  undo(store) {
    if (this.stack.length === 0) {
      return { ok: false, line: "ERR EMPTY" };
    }
    const snapshot = this.stack.pop();
    store.tasks.clear();
    const keys = snapshot.ids();
    for (let index = 0; index < keys.length; index += 1) {
      const tid = keys[index];
      store.tasks.set(tid, snapshot.tasks.get(tid));
    }
    return { ok: true, line: "OK UNDO" };
  }

  depth() {
    return this.stack.length;
  }
}

module.exports = { History: History };
