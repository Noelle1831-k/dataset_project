"use strict";

const { restore } = require("./store");

const JOURNAL_LIMIT = 64;

class Journal {
  constructor(limit) {
    this.entries = [];
    this.limit = limit;
  }

  push(pid, op, image) {
    this.entries.push([pid, op, image]);
    const excess = this.entries.length - this.limit;
    if (excess > 0) {
      this.entries = this.entries.slice(excess);
    }
    return this.entries.length;
  }

  depth() {
    return this.entries.length;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    return entry;
  }

  clear() {
    this.entries = [];
    return 0;
  }
}

function undo(store, journal) {
  const entry = journal.pop();
  if (entry === null) {
    return ["ERR EMPTY"];
  }
  const pid = entry[0];
  const op = entry[1];
  const image = entry[2];
  restore(store, pid, image);
  return ["OK UNDO " + op];
}

function replayDepth(journal) {
  const total = journal.depth();
  let count = 0;
  while (count < total) {
    count += 1;
  }
  return count;
}

module.exports = { JOURNAL_LIMIT, Journal, undo, replayDepth };
