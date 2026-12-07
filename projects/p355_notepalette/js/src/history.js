"use strict";

const { arity, parseUint } = require("./parser");

const STACK_LIMIT = 240;

class History {
  constructor() {
    this.frames = [];
  }

  begin(store) {
    return store.clone();
  }

  commit(snapshot, label) {
    this.frames.push([snapshot, label]);
    while (this.frames.length > STACK_LIMIT) {
      this.frames.shift();
    }
  }

  depth() {
    return this.frames.length;
  }

  peekLabel() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames[this.frames.length - 1][1];
  }

  revert(store, want) {
    let taken = 0;
    let target = null;
    while (taken < want && this.frames.length > 0) {
      const frame = this.frames.pop();
      target = frame[0];
      taken += 1;
    }
    if (target === null) {
      return 0;
    }
    store.restore(target);
    return taken;
  }

  handle(store, toks) {
    if (!arity(toks, 0, 1)) {
      return { ok: false, line: "ERR ARGS" };
    }
    let want = 1;
    if (toks.length === 2) {
      want = parseUint(toks[1], 1, STACK_LIMIT);
      if (want === null) {
        return { ok: false, line: "ERR ARGS" };
      }
    }
    if (this.frames.length === 0) {
      return { ok: false, line: "ERR UNDO" };
    }
    const done = this.revert(store, want);
    return { ok: true, line: "OK UNDO " + done };
  }
}

module.exports = { History, STACK_LIMIT };
