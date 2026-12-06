"use strict";

class History {
  constructor(limit = 20000) {
    this.records = [];
    this.limit = limit;
  }

  remember(record) {
    if (!record) {
      return;
    }
    this.records.push(record);
    if (this.records.length > this.limit) {
      this.records.shift();
    }
  }

  empty() {
    return this.records.length === 0;
  }

  undo(store) {
    if (this.empty()) {
      return "ERR NO_HISTORY";
    }
    const record = this.records.pop();
    const kind = record.kind;
    if (kind === "ADD") {
      store.remove(record.id);
    } else if (kind === "UPDATE") {
      const note = store.get(record.id);
      if (note) {
        note.score = record.oldScore;
        note.lines = record.oldLines;
      }
    } else if (kind === "DEL") {
      store.add(record.note);
    } else if (kind === "BATCH") {
      for (const [ident, oldScore] of record.changes) {
        const note = store.get(ident);
        if (note) {
          note.score = oldScore;
        }
      }
    }
    return `OK UNDO ${kind} ${record.id}`;
  }

  size() {
    return this.records.length;
  }
}

module.exports = { History };
