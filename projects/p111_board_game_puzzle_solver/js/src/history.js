"use strict";

const SET_KIND = "SET";
const CLICK_KIND = "CLICK";

class Entry {
  constructor(kind, r, c, prev) {
    this.kind = kind;
    this.r = r;
    this.c = c;
    this.prev = prev;
  }

  describe() {
    return `${this.kind} ${this.r} ${this.c}`;
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  size() {
    return this.entries.length;
  }

  isEmpty() {
    return this.entries.length === 0;
  }

  recordSet(r, c, prev) {
    this.entries.push(new Entry(SET_KIND, r, c, prev));
  }

  recordClick(r, c) {
    this.entries.push(new Entry(CLICK_KIND, r, c, 0));
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  undo(board) {
    const entry = this.pop();
    if (entry === null) {
      return null;
    }
    if (entry.kind === SET_KIND) {
      board.put(entry.r, entry.c, entry.prev);
    } else {
      board.press(entry.r, entry.c);
    }
    return entry.kind;
  }
}

module.exports = { SET_KIND, CLICK_KIND, Entry, History };
