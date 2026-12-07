"use strict";

const MAX_HISTORY = 10000;

class History {
  constructor() {
    this.records = [];
  }

  pushCreate(ident) {
    if (this.records.length < MAX_HISTORY) {
      this.records.push({ kind: "CREATE", id: ident });
    }
  }

  pushSet(ident, info) {
    if (this.records.length < MAX_HISTORY) {
      this.records.push({
        kind: "SET",
        id: ident,
        pos: info.pos,
        oldValue: info.oldValue,
        oldLen: info.oldLen,
      });
    }
  }

  pushDelete(series) {
    if (this.records.length < MAX_HISTORY) {
      this.records.push({ kind: "DELETE", series });
    }
  }

  undo(store) {
    if (this.records.length === 0) {
      return { error: "EMPTY_HISTORY", count: 0 };
    }
    const record = this.records.pop();
    if (record.kind === "CREATE") {
      store.detach(record.id);
    } else if (record.kind === "SET") {
      const series = store.find(record.id);
      if (series === undefined) {
        return { error: "NOT_FOUND", count: 0 };
      }
      if (record.pos === record.oldLen) {
        if (series.length() > record.oldLen) {
          series.values.pop();
        }
      } else {
        series.values[record.pos] = record.oldValue;
      }
    } else if (!store.restore(record.series)) {
      return { error: "LIMIT", count: 0 };
    }
    return { error: null, count: store.items.size };
  }
}

module.exports = { History, MAX_HISTORY };
