"use strict";

const MAX_ENTRIES = 2000;

class History {
  constructor() {
    this.entries = [];
    this.seq = 0;
  }

  record(kind, a, b, num) {
    this.seq += 1;
    const entry = { seq: this.seq, kind, a, b, num, snapshot: undefined };
    this.entries.push(entry);
    if (this.entries.length > MAX_ENTRIES) {
      this.entries = this.entries.slice(1);
    }
    return entry;
  }

  attach(entry, payload) {
    if (entry !== undefined && entry !== null) {
      entry.snapshot = payload;
    }
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  size() {
    return this.entries.length;
  }

  copyEntries() {
    const result = [];
    for (const entry of this.entries) {
      result.push(entry);
    }
    return result;
  }
}

function render(history, limit) {
  const entries = history.copyEntries();
  let total = entries.length;
  if (limit < total) {
    total = limit;
  }
  const lines = [];
  let index = entries.length - 1;
  let count = 0;
  while (index >= 0 && count < total) {
    const entry = entries[index];
    const kind = entry.kind;
    let b = entry.b;
    if (kind === "FRAME" || kind === "DELETE" || kind === "CATEGORY") {
      b = "-";
    }
    lines.push("EV " + String(entry.seq) + " " + kind + " " + entry.a + " " + b);
    index -= 1;
    count += 1;
  }
  return { head: "HISTORY " + String(entries.length), lines };
}

module.exports = { History, render, MAX_ENTRIES };
