"use strict";

const { MAX_HISTORY } = require("./parser");

class History {
  constructor(limit) {
    this.entries = [];
    this.limit = limit === undefined ? MAX_HISTORY : limit;
    this.dropped = 0;
  }

  size() {
    return this.entries.length;
  }

  push(entry) {
    this.entries.push(entry);
    if (this.entries.length > this.limit) {
      this.entries.shift();
      this.dropped += 1;
    }
  }

  peek() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries[this.entries.length - 1];
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }
}

function needsCapacity(entry) {
  return entry.kind === "DEL" || entry.kind === "PURGE";
}

function replay(store, history) {
  const entry = history.peek();
  if (entry === null) {
    return "ERR EMPTY_HISTORY";
  }
  if (needsCapacity(entry) && store.isFull()) {
    return "ERR CAPACITY";
  }
  history.pop();
  if (entry.kind === "ADD") {
    store.drop(entry.id);
    return `OK UNDO ADD ${entry.id}`;
  }
  if (entry.kind === "UPDATE") {
    const record = store.find(entry.id);
    if (record === null) {
      return "ERR NOT_FOUND";
    }
    record.size = entry.before;
    return `OK UNDO UPDATE ${entry.id} ${record.size}`;
  }
  if (entry.kind === "DEL") {
    store.insert(entry.record.clone());
    return `OK UNDO DEL ${entry.id} ${entry.record.size}`;
  }
  let restored = 0;
  for (let i = 0; i < entry.records.length; i += 1) {
    store.insert(entry.records[i].clone());
    restored += 1;
  }
  return `OK UNDO PURGE ${entry.owner} ${restored}`;
}

module.exports = { History, needsCapacity, replay };
