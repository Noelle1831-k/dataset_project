"use strict";

const parser = require("./parser");
const storeModule = require("./store");

class History {
  constructor(limit) {
    this.limit = limit === undefined ? storeModule.MAX_HISTORY : limit;
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  record(tid, snapshot) {
    if (this.limit <= 0) {
      return;
    }
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    const copy = snapshot === null ? null : snapshot.clone();
    this.entries.push({ tid: tid, snapshot: copy });
  }

  rollback(store, count) {
    let applied = 0;
    while (applied < count && this.entries.length > 0) {
      const entry = this.entries.pop();
      store.restore(entry.tid, entry.snapshot);
      applied += 1;
    }
    return applied;
  }
}

function executeUndo(store, hist, args) {
  if (args.length > 1) {
    return ["ERR ARG"];
  }
  let steps = 1;
  if (args.length === 1) {
    steps = parser.parseIntStrict(args[0]);
    if (steps === null || steps < 1 || steps > 64) {
      return ["ERR ARG"];
    }
  }
  if (hist.depth() === 0) {
    return ["ERR NOHIST"];
  }
  const applied = hist.rollback(store, steps);
  return ["OK UNDO " + applied + " " + hist.depth()];
}

module.exports = {
  History: History,
  executeUndo: executeUndo,
};
