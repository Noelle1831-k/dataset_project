"use strict";

const parser = require("./parser");

class History {
  constructor() {
    this.stack = [];
  }

  push(record) {
    this.stack.push(record);
    return record;
  }

  depth() {
    return this.stack.length;
  }

  pop() {
    if (this.stack.length === 0) {
      throw new parser.Err("EMPTY");
    }
    return this.stack.pop();
  }
}

function undo(store, hist) {
  const record = hist.pop();
  const cmd = record.cmd;
  const jid = record.id;
  const snap = record.snap;
  store.restore(jid, snap);
  return "OK UNDO " + cmd + " " + jid;
}

module.exports = { History, undo };
