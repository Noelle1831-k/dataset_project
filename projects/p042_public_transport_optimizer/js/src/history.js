"use strict";

// Bounded inverse-operation stack replayed by undo().

const parser = require("./parser");

class History {
  constructor(limit) {
    this.entries = [];
    this.limit = limit === undefined ? parser.MAX_HISTORY : limit;
  }

  record(kind, payload) {
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push({ kind, payload });
  }

  undo(store) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    const kind = entry.kind;
    const payload = entry.payload;
    if (kind === "STOP_ADD") {
      store.removeStop(payload.id);
    } else if (kind === "ROUTE_ADD") {
      store.removeRoute(payload.id);
    } else {
      store.addRoute({ ...payload.route });
    }
    return kind;
  }
}

module.exports = { History };
