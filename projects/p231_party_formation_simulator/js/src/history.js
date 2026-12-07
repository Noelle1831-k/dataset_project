"use strict";

const HISTORY_MAX = 64;

class History {
  constructor() {
    this.frames = [];
  }

  reset() {
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  record(store) {
    this.frames.push(store.snapshot());
    while (this.frames.length > HISTORY_MAX) {
      this.frames.shift();
    }
  }

  undo(store, steps) {
    let restored = 0;
    while (restored < steps) {
      if (this.frames.length === 0) {
        break;
      }
      const snap = this.frames.pop();
      store.restore(snap);
      restored += 1;
    }
    return restored;
  }
}

function parseSteps(token) {
  if (!token || token.length === 0) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 1000) {
      return { ok: false, value: 0 };
    }
  }
  if (value < 1) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: value };
}

function undoCommand(store, history, args) {
  if (args.length > 1) {
    return ["ERR ARGS"];
  }
  let steps = 1;
  if (args.length === 1) {
    const parsed = parseSteps(args[0]);
    if (!parsed.ok) {
      return ["ERR ARGS"];
    }
    steps = parsed.value;
  }
  const restored = history.undo(store, steps);
  return ["OK UNDO " + restored + " " + store.count()];
}

module.exports = { History, undoCommand };
