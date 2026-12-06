"use strict";

const { MAX_HISTORY } = require("./store");
const p = require("./parser");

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

  push(entry) {
    this.entries.push(entry);
    if (this.entries.length > MAX_HISTORY) {
      this.entries = this.entries.slice(this.entries.length - MAX_HISTORY);
    }
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  undo(store, n) {
    let done = 0;
    while (done < n) {
      if (this.entries.length === 0) {
        break;
      }
      const entry = this.pop();
      if (entry.kind === "EXP") {
        store.removeExp(entry.eid);
      } else if (entry.kind === "TRIAL") {
        store.removeTrial(entry.tid);
      } else if (entry.kind === "STATE") {
        const exp = store.getExp(entry.eid);
        if (exp !== null) {
          exp.state = entry.prev;
        }
      }
      done += 1;
    }
    return done;
  }
}

function doUndo(store, hist, parts) {
  if (parts.length !== 2) {
    return ["ERR BAD_ARG"];
  }
  const n = p.parsePositive(parts[1]);
  if (n === null) {
    return ["ERR BAD_ARG"];
  }
  const done = hist.undo(store, n);
  return ["OK UNDO " + done];
}

module.exports = { History, doUndo };
