"use strict";

class Scale {
  constructor(scaleId, root, pattern) {
    this.scaleId = scaleId;
    this.root = root;
    this.pattern = pattern.slice();
  }

  degrees() {
    return this.pattern.length;
  }

  span() {
    return this.pattern[this.pattern.length - 1];
  }
}

class Store {
  constructor() {
    this.items = new Map();
    this.sequence = 0;
  }

  get(scaleId) {
    const found = this.items.get(scaleId);
    if (found === undefined) {
      return null;
    }
    return found;
  }

  has(scaleId) {
    return this.items.has(scaleId);
  }

  put(scale) {
    if (!this.items.has(scale.scaleId)) {
      this.sequence += 1;
    }
    this.items.set(scale.scaleId, scale);
    return scale;
  }

  remove(scaleId) {
    if (this.items.has(scaleId)) {
      this.items.delete(scaleId);
      return true;
    }
    return false;
  }

  count() {
    return this.items.size;
  }

  allSorted() {
    const ids = Array.from(this.items.keys()).sort();
    const ordered = [];
    for (const scaleId of ids) {
      ordered.push(this.items.get(scaleId));
    }
    return ordered;
  }
}

module.exports = { Scale, Store };
