"use strict";

const JOURNAL_LIMIT = 8192;

class Journal {
  constructor(limit) {
    this.limit = limit || JOURNAL_LIMIT;
    this.entries = [];
  }

  push(kind, target, fid, lo, hi) {
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push({ kind: kind, target: target, fid: fid, lo: lo, hi: hi });
  }

  pop() {
    return this.entries.pop();
  }

  size() {
    return this.entries.length;
  }
}

function undo(store, journal) {
  if (journal.entries.length === 0) {
    return "ERR NOHIST";
  }
  const last = journal.entries[journal.entries.length - 1];
  if (last.kind === "FILE") {
    if (store.hasTests(last.target)) {
      return "ERR BUSY";
    }
    store.removeFile(last.target);
    journal.pop();
    return "OK UNDO FILE " + last.target;
  }
  if (last.kind === "TEST") {
    const removed = store.removeTest(last.target);
    if (!removed) {
      return "ERR BUSY";
    }
    journal.pop();
    return "OK UNDO TEST " + last.target;
  }
  if (store.getTest(last.target)) {
    return "ERR BUSY";
  }
  if (!store.getFile(last.fid)) {
    return "ERR NOENT";
  }
  store.restoreTest(last.target, last.fid, last.lo, last.hi);
  journal.pop();
  return "OK UNDO DROP " + last.target;
}

module.exports = { JOURNAL_LIMIT, Journal, undo };
