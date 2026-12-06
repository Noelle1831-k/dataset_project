"use strict";

const { HISTORY_LIMIT } = require("./store");

class History {
  constructor(limit) {
    this.limit = limit === undefined ? HISTORY_LIMIT : limit;
    this.records = [];
  }

  depth() {
    return this.records.length;
  }

  record(uid, snapshot) {
    if (this.records.length >= this.limit) {
      this.records.shift();
    }
    this.records.push({ uid: uid, snapshot: snapshot });
  }

  undo(store, count) {
    let done = 0;
    while (done < count && this.records.length > 0) {
      const entry = this.records.pop();
      store.restore(entry.uid, entry.snapshot);
      done += 1;
    }
    return done;
  }

  describe() {
    if (this.records.length === 0) {
      return "0";
    }
    const first = this.records[0].uid;
    const last = this.records[this.records.length - 1].uid;
    return first + ":" + last;
  }
}

module.exports = { History };
