"use strict";

const { makePatient } = require("./store");

const MAX_DEPTH = 4096;
const RESTORE_KEYS = ["name", "age", "plan", "adh", "phy", "fol"];

class History {
  constructor() {
    this.stack = [];
    this.dropped = 0;
  }

  depth() {
    return this.stack.length;
  }

  push(entry) {
    if (entry === null || entry === undefined) {
      return false;
    }
    if (this.stack.length >= MAX_DEPTH) {
      this.stack.shift();
      this.dropped += 1;
    }
    this.stack.push(entry);
    return true;
  }

  peek() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1];
  }

  pop() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack.pop();
  }

  clear() {
    const count = this.stack.length;
    this.stack = [];
    return count;
  }

  undo(store) {
    const entry = this.pop();
    if (entry === null) {
      return "ERR EMPTY";
    }
    if (entry.kind === "add") {
      store.remove(entry.id);
      return null;
    }
    if (entry.kind === "del") {
      const record = entry.record;
      if (record !== null) {
        const restored = makePatient(record.id, record.name, record.age,
          record.plan, record.adh, record.phy, record.fol);
        store.insert(restored);
      }
      return null;
    }
    if (entry.kind === "set") {
      const current = store.get(entry.id);
      if (current === null || entry.record === null) {
        return "ERR NOENT";
      }
      for (const key of RESTORE_KEYS) {
        current[key] = entry.record[key];
      }
      return null;
    }
    return "ERR EMPTY";
  }

  replay(store, times) {
    let applied = 0;
    while (applied < times) {
      const code = this.undo(store);
      if (code !== null) {
        break;
      }
      applied += 1;
    }
    return applied;
  }
}

module.exports = { History, MAX_DEPTH };
