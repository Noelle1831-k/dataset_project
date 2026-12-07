"use strict";

class Store {
  constructor() {
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  has(ident) {
    return this.items.has(ident);
  }

  get(ident) {
    return this.items.get(ident);
  }

  put(item) {
    this.items.set(item.id, Object.assign({}, item));
  }

  remove(ident) {
    this.items.delete(ident);
  }

  snapshot() {
    const copy = new Map();
    for (const [key, value] of this.items.entries()) {
      copy.set(key, Object.assign({}, value));
    }
    return copy;
  }

  restore(snapshot) {
    this.items = new Map();
    for (const [key, value] of snapshot.entries()) {
      this.items.set(key, Object.assign({}, value));
    }
  }

  ordered() {
    const result = Array.from(this.items.values());
    result.sort((first, second) => {
      if (first.layer !== second.layer) {
        return first.layer - second.layer;
      }
      if (first.id < second.id) {
        return -1;
      }
      return first.id > second.id ? 1 : 0;
    });
    return result;
  }

  layers() {
    const counts = new Map();
    for (const item of this.items.values()) {
      const current = counts.get(item.layer) || 0;
      counts.set(item.layer, current + 1);
    }
    return Array.from(counts.entries()).sort((a, b) => a[0] - b[0]);
  }
}

module.exports = { Store };
