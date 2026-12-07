"use strict";

// Bounded LIFO transaction journal recording inverse snapshots.

const MAX_ENTRIES = 4096;

function createJournal() {
  return {
    entries: [],
    pushes: 0,
    pops: 0,

    push(op, payload) {
      if (this.entries.length >= MAX_ENTRIES) {
        return false;
      }
      this.entries.push({ op, payload });
      this.pushes += 1;
      return true;
    },

    pop() {
      if (this.entries.length === 0) {
        return null;
      }
      this.pops += 1;
      return this.entries.pop();
    },

    depth() {
      return this.entries.length;
    },

    clear() {
      this.entries = [];
      this.pushes = 0;
      this.pops = 0;
    },
  };
}

module.exports = { createJournal, MAX_ENTRIES };
