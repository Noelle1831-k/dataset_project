"use strict";

const { copyItem } = require("./store");

class History {
  constructor() {
    this.stack = [];
  }

  push(op, itemId, previous) {
    this.stack.push({
      op: op,
      id: itemId,
      previous: copyItem(previous),
    });
  }

  pop() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack.pop();
  }

  depth() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }
}

function snapshotMatches(snapshot, op, itemId) {
  if (snapshot === null || snapshot === undefined) {
    return false;
  }
  return snapshot.op === op && snapshot.id === itemId;
}

module.exports = { History, snapshotMatches };
