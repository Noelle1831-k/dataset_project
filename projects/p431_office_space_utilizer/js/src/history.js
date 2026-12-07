"use strict";

const MAX_HISTORY = 512;

class History {
  constructor() {
    this.records = [];
  }

  depth() {
    return this.records.length;
  }

  push(op, snapshot, previous) {
    if (this.records.length >= MAX_HISTORY) {
      this.records.shift();
    }
    const entry = { op, room: snapshot, previous };
    this.records.push(entry);
    return entry;
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }

  applyUndo(store) {
    const entry = this.pop();
    if (entry === null) {
      return null;
    }
    const snap = entry.room;
    if (entry.op === "add") {
      store.drop(snap.id);
      return snap.id;
    }
    if (entry.op === "occ") {
      const room = store.get(snap.id);
      if (room === null) {
        return null;
      }
      room.occupancy = entry.previous;
      return snap.id;
    }
    if (entry.op === "del") {
      store.restore(snap);
      return snap.id;
    }
    return null;
  }
}

function undoLine(history, store) {
  if (history.depth() === 0) {
    return "ERR EMPTY";
  }
  const id = history.applyUndo(store);
  if (id === null) {
    return "ERR EMPTY";
  }
  return "OK UNDO " + id;
}

module.exports = { MAX_HISTORY, History, undoLine };
