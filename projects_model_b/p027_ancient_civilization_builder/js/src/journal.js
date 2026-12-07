"use strict";

class JournalError extends Error {
  constructor(code, detail = "") {
    super(code);
    this.code = code;
    this.detail = detail;
  }
}

function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

function createJournal(limit = 4096) {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(label, state, items) {
    entries.push({ label, state: clone(state), items: clone(items) });
    while (entries.length > limit) {
      entries.shift();
    }
  }

  function depth() {
    return entries.length;
  }

  function dropLast() {
    entries.pop();
  }

  function rollback(count) {
    if (count < 1) {
      throw new JournalError("ARG", String(count));
    }
    if (count > entries.length) {
      throw new JournalError("EMPTY", String(count));
    }
    const snap = entries[entries.length - count];
    entries.splice(entries.length - count, count);
    return { state: clone(snap.state), items: clone(snap.items), label: snap.label };
  }

  return { clear, record, depth, dropLast, rollback };
}

module.exports = { JournalError, createJournal };
