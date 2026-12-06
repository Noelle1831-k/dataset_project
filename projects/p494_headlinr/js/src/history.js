"use strict";

const MAX_HISTORY = 1000;

const KIND_ADD = "ADD";
const KIND_DEL = "DEL";
const KIND_UPDATE = "UPDATE";
const KIND_BOOK = "BOOK";
const KIND_PREF = "PREF";
const KIND_DROP = "DROP";

class Record {
  constructor(kind, payload) {
    this.kind = kind;
    this.payload = payload;
  }

  label() {
    return this.kind;
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(record) {
    this.entries.push(record);
    if (this.entries.length > MAX_HISTORY) {
      this.entries.shift();
    }
    return true;
  }

  canUndo() {
    return this.entries.length > 0;
  }

  popOne() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  take(count) {
    const taken = [];
    let step = 0;
    while (step < count && this.entries.length > 0) {
      taken.push(this.entries.pop());
      step += 1;
    }
    return taken;
  }

  peekKind() {
    if (this.entries.length === 0) {
      return "";
    }
    return this.entries[this.entries.length - 1].kind;
  }
}

module.exports = {
  MAX_HISTORY,
  KIND_ADD,
  KIND_DEL,
  KIND_UPDATE,
  KIND_BOOK,
  KIND_PREF,
  KIND_DROP,
  Record,
  History,
};
