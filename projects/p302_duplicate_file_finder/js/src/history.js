"use strict";

class History {
  constructor(capacity = 4096) {
    this.actions = [];
    this.capacity = capacity;
  }

  record(kind, record) {
    if (this.actions.length >= this.capacity) {
      return false;
    }
    this.actions.push({ kind: kind, record: Object.assign({}, record) });
    return true;
  }

  undo(store) {
    if (this.actions.length === 0) {
      return null;
    }
    const action = this.actions.pop();
    const kind = action.kind;
    const record = action.record;
    if (kind === "ADD") {
      store.remove(record.id);
    } else if (kind === "DELETE") {
      store.insert(record);
    } else if (kind === "UPDATE") {
      store.replace(record);
    } else {
      return null;
    }
    return { kind: kind, id: record.id };
  }

  size() {
    return this.actions.length;
  }

  clear() {
    this.actions = [];
  }
}

module.exports = { History };
