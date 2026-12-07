"use strict";

const MAX_HISTORY = 200;

class History {
  constructor() {
    this.entries = [];
    this.dropped = 0;
  }

  depth() {
    return this.entries.length;
  }

  isEmpty() {
    return this.entries.length === 0;
  }

  clear() {
    this.entries = [];
    this.dropped = 0;
  }

  push(entry) {
    if (entry === null || entry === undefined) {
      return false;
    }
    this.entries.push(entry);
    while (this.entries.length > MAX_HISTORY) {
      this.entries.shift();
      this.dropped += 1;
    }
    return true;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries[this.entries.length - 1];
    this.entries = this.entries.slice(0, this.entries.length - 1);
    return entry;
  }

  restore(entry, store) {
    const kind = entry.kind;
    if (kind === "ADD") {
      const target = store.get(entry.id);
      if (target === undefined) {
        return false;
      }
      store.drop(entry.id);
      return true;
    }
    if (kind === "UPDATE") {
      const before = entry.before;
      const target = store.get(before.itemId);
      if (target === undefined) {
        return false;
      }
      target.qty = before.qty;
      target.value = before.value;
      target.expires = before.expires;
      store.revision += 1;
      return true;
    }
    if (kind === "REMOVE") {
      store.put(entry.item.copy());
      return true;
    }
    if (kind === "TICK") {
      let restored = false;
      for (let i = 0; i < entry.touched.length; i += 1) {
        const pair = entry.touched[i];
        const target = store.get(pair[0]);
        if (target === undefined) {
          continue;
        }
        target.expires = pair[1];
        restored = true;
      }
      if (restored) {
        store.revision += 1;
      }
      return restored;
    }
    return false;
  }

  undo(store) {
    const entry = this.pop();
    if (entry === null) {
      return { code: "EMPTY_HISTORY", kind: "" };
    }
    this.restore(entry, store);
    return { code: null, kind: entry.kind };
  }
}

module.exports = { History, MAX_HISTORY };
