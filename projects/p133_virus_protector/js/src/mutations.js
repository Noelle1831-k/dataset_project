"use strict";

const { STATUS_DETECTED, STATUS_QUARANTINED, STATUS_REMOVED } = require("./parser");

class Mutations {
  constructor(store, history) {
    this.store = store;
    this.history = history;
  }

  scan(ident, name, severity, size) {
    if (this.store.contains(ident)) {
      return "ERR EXISTS";
    }
    this.store.add(ident, name, severity, size);
    this.history.recordCreate(ident);
    return "OK SCAN " + ident;
  }

  update(ident, severity, size) {
    const threat = this.store.get(ident);
    if (threat === undefined) {
      return "ERR NOT_FOUND";
    }
    if (threat.status === STATUS_REMOVED) {
      return "ERR TRANSITION";
    }
    this.history.recordChange(threat);
    threat.severity = severity;
    threat.size = size;
    return "OK UPDATE " + ident + " " + String(severity) + " " + String(size);
  }

  isolate(ident) {
    const threat = this.store.get(ident);
    if (threat === undefined) {
      return "ERR NOT_FOUND";
    }
    if (threat.status !== STATUS_DETECTED) {
      return "ERR TRANSITION";
    }
    this.history.recordChange(threat);
    threat.status = STATUS_QUARANTINED;
    return "OK ISOLATE " + ident;
  }

  purge(ident) {
    const threat = this.store.get(ident);
    if (threat === undefined) {
      return "ERR NOT_FOUND";
    }
    if (threat.status === STATUS_REMOVED) {
      return "ERR TRANSITION";
    }
    this.history.recordChange(threat);
    threat.status = STATUS_REMOVED;
    return "OK PURGE " + ident;
  }

  undo(count) {
    if (!this.history.canUndo(count)) {
      return "ERR UNDO_RANGE";
    }
    this.history.undo(this.store, count);
    return "OK UNDO " + String(count);
  }
}

module.exports = { Mutations };
