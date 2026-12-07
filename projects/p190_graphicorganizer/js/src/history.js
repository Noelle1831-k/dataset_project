"use strict";

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  recordAdd(ident) {
    this.entries.push({ op: "ADD", id: ident, item: null });
  }

  recordUpdate(item) {
    this.entries.push({ op: "UPDATE", id: item.id, item: Object.assign({}, item) });
  }

  recordDelete(item) {
    this.entries.push({ op: "DELETE", id: item.id, item: Object.assign({}, item) });
  }

  popEntry() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }
}

module.exports = { History };
