"use strict";

// Undo stack: action recording and inverse state replay.

const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }

  push(entry) {
    if (this.stack.length >= MAX_HISTORY) {
      this.stack.shift();
    }
    this.stack.push(entry);
  }

  recordLoad(pid) {
    this.push({ kind: "load", id: pid, chords: [] });
  }

  recordEdit(pid, chords) {
    this.push({ kind: "edit", id: pid, chords: chords.slice() });
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    if (entry.kind === "load") {
      store.remove(entry.id);
      return "LOAD " + entry.id;
    }
    if (store.setChords(entry.id, entry.chords)) {
      return "EDIT " + entry.id;
    }
    return null;
  }
}

module.exports = { History: History, MAX_HISTORY: MAX_HISTORY };
