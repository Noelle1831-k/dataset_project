"use strict";

const { HISTORY_LIMIT, Entry } = require("./store");

class History {
  constructor() {
    this.records = [];
    this.opsTotal = 0;
  }

  push(record) {
    this.records.push(record);
    this.opsTotal += 1;
    if (this.records.length > HISTORY_LIMIT) {
      this.records.shift();
    }
  }

  depth() {
    return this.records.length;
  }

  undo(store, count) {
    let applied = 0;
    while (applied < count && this.records.length > 0) {
      const record = this.records.pop();
      const kind = record[0];
      if (kind === "ADD") {
        store.remove(record[1]);
        store.reclaim(record[1]);
      } else if (kind === "UPD") {
        store.setSize(record[1], record[2]);
      } else if (kind === "DEL") {
        store.restore(new Entry(record[1], record[2], record[3], record[4]));
      }
      applied += 1;
    }
    return applied;
  }
}

function opUndo(store, hist, count) {
  if (hist.depth() === 0) {
    return "ERR NOTHING";
  }
  const applied = hist.undo(store, count);
  return "OK " + applied;
}

module.exports = { History, opUndo };
