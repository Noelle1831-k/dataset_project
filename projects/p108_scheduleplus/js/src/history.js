"use strict";

class HistoryStack {
  constructor() {
    this.records = [];
  }

  size() {
    return this.records.length;
  }

  clear() {
    this.records = [];
  }

  push(op, task) {
    this.records.push({ op: op, task: Object.assign({}, task) });
    return this.records.length;
  }

  peek() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records[this.records.length - 1];
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }
}

function recordAdd(hist, task) {
  return hist.push("ADD", task);
}

function recordUpdate(hist, old) {
  return hist.push("UPDATE", old);
}

function recordDelete(hist, task) {
  return hist.push("DEL", task);
}

module.exports = { HistoryStack, recordAdd, recordUpdate, recordDelete };
