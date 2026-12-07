"use strict";
/* Bounded undo stack that stores full-registry snapshots. */

const storeMod = require("./store");
const UNDO_LIMIT = 64;

class History {
  constructor(limit) {
    this.limit = limit === undefined ? UNDO_LIMIT : limit;
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  push(store) {
    if (this.frames.length >= this.limit) {
      this.frames.shift();
    }
    this.frames.push(storeMod.clone_store(store));
    return this.depth();
  }

  discard() {
    if (this.frames.length) {
      this.frames.pop();
    }
    return this.depth();
  }

  undo(store) {
    if (!this.frames.length) {
      return -1;
    }
    const frame = this.frames.pop();
    storeMod.restore_store(store, frame);
    return this.depth();
  }
}

function handle_undo(store, history) {
  const remaining = history.undo(store);
  if (remaining < 0) {
    return ["ERR UNDO_EMPTY"];
  }
  return ["OK UNDO " + remaining];
}

module.exports = { UNDO_LIMIT, History, handle_undo };
