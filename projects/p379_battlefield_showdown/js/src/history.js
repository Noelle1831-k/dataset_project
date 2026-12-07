"use strict";

const { parseRanged } = require("./parser");
const { arenaSnapshot, restoreArena } = require("./store");

const MAX_DEPTH = 256;

class History {
  constructor(limit) {
    this.limit = limit === undefined ? MAX_DEPTH : limit;
    this.stack = [];
  }

  record(arena) {
    this.stack.push(arenaSnapshot(arena));
    if (this.stack.length > this.limit) {
      this.stack.shift();
    }
  }

  depth() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }

  undo(arena, count) {
    if (this.stack.length === 0) {
      return -1;
    }
    let restored = 0;
    let chosen = null;
    while (restored < count && this.stack.length > 0) {
      chosen = this.stack.pop();
      restored += 1;
    }
    if (chosen !== null) {
      restoreArena(arena, chosen);
    }
    return restored;
  }
}

function cmdUndo(arena, history, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const parsed = parseRanged(tokens[1], 1, MAX_DEPTH);
  if (!parsed.ok) {
    return ["ERR ARG"];
  }
  if (history.depth() === 0) {
    return ["ERR NO_HISTORY"];
  }
  const restored = history.undo(arena, parsed.value);
  return ["OK UNDO " + String(parsed.value) + " " + String(restored)];
}

module.exports = { MAX_DEPTH, History, cmdUndo };
