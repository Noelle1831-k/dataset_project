"use strict";

const HISTORY_LIMIT = 256;

class History {
  constructor() {
    this.records = [];
    this.evicted = 0;
  }

  depth() {
    return this.records.length;
  }

  push(record) {
    if (record === null || record === undefined) {
      return false;
    }
    if (this.records.length >= HISTORY_LIMIT) {
      this.records.shift();
      this.evicted += 1;
    }
    this.records.push(record);
    return true;
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }

  undo(store, steps) {
    let applied = 0;
    while (applied < steps) {
      const record = this.pop();
      if (record === null) {
        break;
      }
      if (record.kind === "add") {
        store.remove(record.id);
      } else if (record.kind === "del") {
        store.restore(record.snapshot);
      } else if (record.kind === "transpose") {
        const scale = store.get(record.id);
        if (scale !== null) {
          const raw = scale.root - record.delta;
          scale.root = ((raw % 12) + 12) % 12;
          scale.rev += 1;
        }
      } else if (record.kind === "play") {
        const scale = store.get(record.id);
        if (scale !== null) {
          if (scale.plays > 0) {
            scale.plays -= 1;
          }
          scale.rev += 1;
        }
      }
      applied += 1;
    }
    return applied;
  }
}

module.exports = { History, HISTORY_LIMIT };
