"use strict";

class History {
  constructor(limit) {
    this.stack = [];
    this.limit = limit === undefined ? 256 : limit;
  }

  record(action, ident, before, after) {
    const entry = {
      action,
      ident,
      before: before === null ? null : before.clone(),
      after: after === null ? null : after.clone(),
    };
    this.stack.push(entry);
    if (this.stack.length > this.limit) {
      this.stack.shift();
    }
  }

  empty() {
    return this.stack.length === 0;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    if (entry.action === "ADD") {
      store.remove(entry.ident);
    } else if (entry.action === "UPDATE") {
      store.replace(entry.before.clone());
    } else if (entry.action === "DEL") {
      store.insert(entry.before.clone());
    }
    return [entry.action, entry.ident];
  }
}

module.exports = { History };
