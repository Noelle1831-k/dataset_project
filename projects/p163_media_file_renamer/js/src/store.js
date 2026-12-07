"use strict";

const pr = require("./parser");

const MAX_ITEMS = 256;

class Store {
  constructor(limit) {
    this.limit = limit === undefined ? MAX_ITEMS : limit;
    this.items = [];
  }

  count() {
    return this.items.length;
  }

  find(id) {
    for (let i = 0; i < this.items.length; i++) {
      if (this.items[i].id === id) {
        return this.items[i];
      }
    }
    return null;
  }

  nameOwner(name, skipId) {
    for (let i = 0; i < this.items.length; i++) {
      const rec = this.items[i];
      if (rec.name === name && rec.id !== skipId) {
        return rec.id;
      }
    }
    return null;
  }

  hasCapacity() {
    return this.items.length < this.limit;
  }

  insert(rec) {
    if (!this.hasCapacity()) {
      throw new pr.CmdError("FULL");
    }
    this.items.push(rec);
    return rec;
  }

  remove(id) {
    for (let i = 0; i < this.items.length; i++) {
      if (this.items[i].id === id) {
        return this.items.splice(i, 1)[0];
      }
    }
    return null;
  }

  snapshot() {
    return this.items.map(function (rec) {
      return Object.assign({}, rec);
    });
  }

  restore(snap) {
    this.items = snap.map(function (rec) {
      return Object.assign({}, rec);
    });
  }

  sortedItems() {
    return this.items.slice().sort(function (left, right) {
      return pr.compareText(left.id, right.id);
    });
  }

  byKind(kind) {
    const pool = this.sortedItems();
    if (kind === "ALL") {
      return pool;
    }
    return pool.filter(function (rec) {
      return rec.kind === kind;
    });
  }

  kindCount(kind) {
    let total = 0;
    for (let i = 0; i < this.items.length; i++) {
      if (this.items[i].kind === kind) {
        total += 1;
      }
    }
    return total;
  }
}

module.exports = { MAX_ITEMS, Store };
