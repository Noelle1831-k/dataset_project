"use strict";

const parser = require("./parser");

const HISTORY_LIMIT = 128;

class History {
  constructor() {
    this.states = [];
  }

  push(snap) {
    if (this.states.length >= HISTORY_LIMIT) {
      this.states.shift();
    }
    this.states.push(snap);
  }

  undo(store, k) {
    let done = 0;
    while (done < k && this.states.length > 0) {
      const snap = this.states.pop();
      store.restore(snap);
      done += 1;
    }
    return done;
  }
}

function handleUndo(store, hist, args) {
  if (args.length > 1) {
    return ["ERR ARG"];
  }
  let k = 1;
  if (args.length === 1) {
    k = parser.asInt(args[0]);
    if (!parser.inRange(k, 1, HISTORY_LIMIT)) {
      return ["ERR RANGE"];
    }
  }
  const rolled = hist.undo(store, k);
  return ["OK UNDO " + rolled];
}

module.exports = { HISTORY_LIMIT, History, handleUndo };
