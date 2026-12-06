"use strict";

class Store {
  constructor() {
    this.items = new Map();
  }

  size() {
    return this.items.size;
  }

  has(wid) {
    return this.items.has(wid);
  }

  get(wid) {
    if (this.items.has(wid)) {
      return this.items.get(wid);
    }
    return undefined;
  }

  put(rec) {
    this.items.set(rec.id, rec);
  }

  remove(wid) {
    if (this.items.has(wid)) {
      this.items.delete(wid);
      return true;
    }
    return false;
  }

  ids() {
    const keys = [];
    for (const wid of this.items.keys()) {
      keys.push(wid);
    }
    keys.sort();
    return keys;
  }

  ordered() {
    const out = [];
    for (const wid of this.ids()) {
      out.push(this.items.get(wid));
    }
    return out;
  }

  cultures() {
    const seen = new Set();
    for (const rec of this.items.values()) {
      seen.add(rec.culture);
    }
    return seen;
  }

  byMedium(medium) {
    const out = [];
    for (const wid of this.ids()) {
      const rec = this.items.get(wid);
      if (medium === "*" || rec.medium === medium) {
        out.push(rec);
      }
    }
    return out;
  }
}

module.exports = { Store };
