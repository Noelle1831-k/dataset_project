"use strict";

class Entry {
  constructor(action, ident, snapshot, hasSnapshot) {
    this.action = action;
    this.ident = ident;
    this.snapshot = snapshot;
    this.hasSnapshot = hasSnapshot;
  }
}

class History {
  constructor() { this.entries = []; }
  push(action, rec, hasSnapshot = true) {
    const snap = hasSnapshot && rec ? rec.copy() : null;
    this.entries.push(new Entry(action, rec.id, snap, hasSnapshot));
  }
  pop() {
    if (this.entries.length === 0) { return null; }
    return this.entries.pop();
  }
}

function handleUndo(store, history) {
  const entry = history.pop();
  if (entry === null) { return "ERR EMPTY_HISTORY"; }
  if (entry.action === "ADD") { store.remove(entry.ident); }
  else { store.put(entry.snapshot); }
  return "OK UNDO " + entry.action + " " + entry.ident;
}

module.exports = { Entry, History, handleUndo };
