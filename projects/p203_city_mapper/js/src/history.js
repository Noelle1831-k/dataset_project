"use strict";

const KIND_ADD = 0;
const KIND_UPD = 1;
const KIND_DEL = 2;

class HistoryEntry {
  constructor(kind, legId, snapshot, oldDist, oldDur) {
    this.kind = kind;
    this.legId = legId;
    this.snapshot = snapshot;
    this.oldDist = oldDist;
    this.oldDur = oldDur;
  }
}

class History {
  constructor() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  recordAdd(leg) {
    this.stack.push(new HistoryEntry(KIND_ADD, leg.legId, leg.copy(), leg.dist, leg.dur));
  }

  recordUpdate(leg) {
    this.stack.push(new HistoryEntry(KIND_UPD, leg.legId, null, leg.dist, leg.dur));
  }

  recordDelete(leg) {
    this.stack.push(new HistoryEntry(KIND_DEL, leg.legId, leg.copy(), leg.dist, leg.dur));
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    if (entry.kind === KIND_ADD) {
      store.drop(entry.legId);
    } else if (entry.kind === KIND_UPD) {
      store.touch(entry.legId, entry.oldDist, entry.oldDur);
    } else if (entry.kind === KIND_DEL) {
      if (store.find(entry.legId) === null && entry.snapshot !== null) {
        store.restore(entry.snapshot);
      }
    }
    return entry.legId;
  }
}

module.exports = { KIND_ADD, KIND_UPD, KIND_DEL, HistoryEntry, History };
