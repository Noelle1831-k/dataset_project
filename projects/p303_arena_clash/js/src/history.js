"use strict";

const lex = require("./parser");

class History {
  constructor(limit) {
    this.limit = limit;
    this.stack = [];
  }

  push(snap) {
    if (this.stack.length >= this.limit) {
      this.stack.shift();
    }
    this.stack.push(snap);
  }

  depth() {
    return this.stack.length;
  }

  top() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1];
  }

  pop() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack.pop();
  }
}

function doUndo(st, hist, toks) {
  if (toks.length !== 1) {
    return [lex.err("ARGS")];
  }
  const snap = hist.pop();
  if (snap === null) {
    return [lex.err("NO_UNDO")];
  }
  st.restore(snap);
  return ["OK UNDO " + st.tick];
}

module.exports = { History, doUndo };
