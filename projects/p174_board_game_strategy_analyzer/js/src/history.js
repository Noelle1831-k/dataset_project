"use strict";

const { Strategy } = require("./store");

const HISTORY_LIMIT = 256;

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(kind, snapshot) {
    this.entries.push({ kind: kind, snap: snapshot });
    while (this.entries.length > HISTORY_LIMIT) {
      this.entries.shift();
    }
  }

  revert(record, store) {
    const kind = record.kind;
    const snap = record.snap;
    if (kind === "A") {
      store.remove(snap.sid);
      return;
    }
    let strat = store.get(snap.sid);
    if (strat === undefined) {
      strat = new Strategy(snap.sid, snap.name, snap.lane, snap.power);
    }
    strat.restore(snap);
    store.insert(strat);
  }

  undo(steps, store) {
    let applied = 0;
    while (applied < steps && this.entries.length > 0) {
      const record = this.entries.pop();
      this.revert(record, store);
      applied += 1;
    }
    return applied;
  }
}

module.exports = { History, HISTORY_LIMIT };
