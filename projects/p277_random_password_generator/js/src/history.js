"use strict";

const MAX_HISTORY = 64;

class Snapshot {
  constructor(action, name, before) {
    this.action = action;
    this.name = name;
    this.before = before === null ? null : before.copy();
  }
}

class History {
  constructor() {
    this.items = [];
  }

  record(action, name, before) {
    this.items.push(new Snapshot(action, name, before));
    if (this.items.length > MAX_HISTORY) {
      this.items.shift();
    }
  }

  depth() {
    return this.items.length;
  }

  undo(store) {
    if (this.items.length === 0) {
      return null;
    }
    const snapshot = this.items.pop();
    if (snapshot.before === null) {
      store.remove(snapshot.name);
    } else {
      store.upsert(snapshot.before);
    }
    return snapshot;
  }
}

module.exports = { MAX_HISTORY, Snapshot, History };
