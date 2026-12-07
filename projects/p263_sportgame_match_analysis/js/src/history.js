"use strict";

class History {
  constructor() {
    this.entries = [];
  }

  push(action, matchId, before, after) {
    this.entries.push({
      action,
      id: matchId,
      before,
      after,
    });
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  size() {
    return this.entries.length;
  }

  lastAction() {
    if (this.entries.length === 0) {
      return "-";
    }
    return this.entries[this.entries.length - 1].action;
  }
}

module.exports = { History };
