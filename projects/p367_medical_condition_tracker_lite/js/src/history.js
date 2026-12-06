"use strict";

const parser = require("./parser");

class History {
  constructor(limit) {
    this.entries = [];
    this.limit = limit === undefined ? 4096 : limit;
    this.applied = 0;
  }

  record(store, command) {
    const snap = store.snapshot();
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push([command, snap]);
  }

  clear() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  undo(store, tokens) {
    if (tokens.length !== 1) {
      return { ok: false, lines: ["ERR ARGS"] };
    }
    if (this.depth() === 0) {
      return { ok: false, lines: ["ERR EMPTY"] };
    }
    const top = this.entries.pop();
    const command = top[0];
    store.restore(top[1]);
    this.applied += 1;
    return { ok: true, lines: ["OK UNDO " + command] };
  }
}

module.exports = { History };
