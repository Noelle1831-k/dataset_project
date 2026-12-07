"use strict";

const MAX_HISTORY = 5000;

class HistoryEntry {
  constructor(op, trackId, snapshot) {
    this.op = op;
    this.trackId = trackId;
    this.snapshot = snapshot;
  }

  describe() {
    return this.op + " " + this.trackId;
  }
}

class History {
  constructor() {
    this.entries = [];
    this.records = 0;
  }

  recordAdd(trackId, preImage) {
    this.push(new HistoryEntry("ADD", trackId, preImage));
  }

  recordSet(trackId, preImage) {
    this.push(new HistoryEntry("SET", trackId, preImage));
  }

  recordDel(trackId, preImage) {
    this.push(new HistoryEntry("DEL", trackId, preImage));
  }

  push(entry) {
    if (this.entries.length >= MAX_HISTORY) {
      const trimmed = [];
      for (let index = 1; index < this.entries.length; index += 1) {
        trimmed.push(this.entries[index]);
      }
      this.entries = trimmed;
    }
    this.entries.push(entry);
    this.records += 1;
  }

  depth() {
    return this.entries.length;
  }

  empty() {
    return this.entries.length === 0;
  }

  pop() {
    if (this.empty()) {
      return null;
    }
    const entry = this.entries[this.entries.length - 1];
    this.entries = this.entries.slice(0, this.entries.length - 1);
    return entry;
  }

  peek() {
    if (this.empty()) {
      return null;
    }
    return this.entries[this.entries.length - 1];
  }

  opCounts() {
    const counts = {};
    for (const entry of this.entries) {
      if (counts[entry.op] === undefined) {
        counts[entry.op] = 1;
      } else {
        counts[entry.op] += 1;
      }
    }
    return counts;
  }
}

module.exports = { MAX_HISTORY, HistoryEntry, History };
