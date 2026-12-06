"use strict";

const HISTORY_CAP = 64;

class History {
  constructor() {
    this.records = [];
  }

  record(entry) {
    this.records.push(entry);
    while (this.records.length > HISTORY_CAP) {
      this.records.shift();
    }
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }

  depth() {
    return this.records.length;
  }

  empty() {
    return this.records.length === 0;
  }
}

function undoLast(vault, history) {
  const entry = history.pop();
  if (entry === null) {
    return ["UNDO empty"];
  }
  const op = entry[0];
  const vid = entry[1];
  const vol = vault.find(vid);
  if (vol === null) {
    return ["UNDO failed"];
  }
  if (op === "CREATE") {
    vault.remove(vid);
    return ["UNDO ok"];
  }
  if (op === "BACKUP" || op === "SNAP") {
    vol.truncate(entry[2]);
    return ["UNDO ok"];
  }
  return ["UNDO failed"];
}

module.exports = { HISTORY_CAP, History, undoLast };
