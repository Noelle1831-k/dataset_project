"use strict";

const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.records = [];
  }

  depth() {
    return this.records.length;
  }

  isEmpty() {
    return this.records.length === 0;
  }

  push(record) {
    if (this.records.length >= MAX_HISTORY) {
      this.records.shift();
    }
    this.records.push(record);
  }

  peek() {
    if (this.isEmpty()) {
      return null;
    }
    return this.records[this.records.length - 1];
  }

  pop() {
    const record = this.peek();
    if (record === null) {
      return null;
    }
    this.records.pop();
    return record;
  }

  lastKind() {
    const record = this.peek();
    if (record === null) {
      return "NONE";
    }
    return record.kind;
  }

  clear() {
    this.records = [];
  }
}

module.exports = { History, MAX_HISTORY };
