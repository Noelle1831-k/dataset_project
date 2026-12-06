"use strict";

const { MAX_HISTORY, copyObject } = require("./store");

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  record(oid, before) {
    if (this.entries.length >= MAX_HISTORY) {
      this.entries.shift();
    }
    this.entries.push({ id: oid, before: copyObject(before) });
  }

  undo(catalog) {
    if (this.entries.length === 0) {
      return false;
    }
    const entry = this.entries.pop();
    const before = entry.before;
    if (before === null) {
      catalog.remove(entry.id);
      return true;
    }
    const current = catalog.find(entry.id);
    if (current === null) {
      catalog.insert(before);
    } else {
      const fields = ["name", "kind", "ra", "dec", "mag", "const"];
      for (let i = 0; i < fields.length; i += 1) {
        current[fields[i]] = before[fields[i]];
      }
    }
    return true;
  }

  clear() {
    this.entries = [];
  }

  describe() {
    const parts = [];
    for (let i = 0; i < this.entries.length; i += 1) {
      parts.push(String(this.entries[i].id));
    }
    return parts.join(" ");
  }
}

module.exports = { History };
