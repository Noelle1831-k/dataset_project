"use strict";

const MAX_ENTRIES = 256;

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(entry) {
    this.entries.push(entry);
    while (this.entries.length > MAX_ENTRIES) {
      this.entries.shift();
    }
  }

  recordAdd(ident) {
    this.push({ action: "ADD", ident: ident, field: "", snapshot: null, oldValue: 0 });
  }

  recordUpdate(ident, field, oldValue) {
    this.push({ action: "UPDATE", ident: ident, field: field, snapshot: null, oldValue: oldValue });
  }

  recordDelete(item) {
    this.push({ action: "DEL", ident: item.ident, field: "", snapshot: item.copy(), oldValue: 0 });
  }

  undo(store) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    if (entry.action === "ADD") {
      store.erase(entry.ident);
    } else if (entry.action === "DEL") {
      if (entry.snapshot !== null) {
        store.insert(entry.snapshot);
      }
    } else if (entry.action === "UPDATE") {
      const target = store.get(entry.ident);
      if (target !== null) {
        target.setField(entry.field, entry.oldValue);
      }
    }
    return [entry.action, entry.ident];
  }

  clear() {
    this.entries = [];
  }
}

module.exports = { MAX_ENTRIES, History };
