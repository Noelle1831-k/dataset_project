"use strict";

const { findUnit, removeUnit, restoreUnit } = require("./store");

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  record(kind, data) {
    this.entries.push({ kind, data });
  }

  undo(state) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    const kind = entry.kind;
    const data = entry.data;
    if (kind === "RECRUIT") {
      removeUnit(state, data);
      return [kind, data];
    }
    if (kind === "DISMISS") {
      restoreUnit(state, data);
      return [kind, data.uid];
    }
    if (kind === "DEPLOY") {
      const unit = findUnit(state, data);
      if (unit !== null) {
        unit.deployed = false;
      }
      return [kind, data];
    }
    return null;
  }
}

module.exports = { History };
