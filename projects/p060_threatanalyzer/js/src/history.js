"use strict";

const { makeThreat } = require("./store");

class History {
  constructor() {
    this.actions = [];
  }

  record(kind, snapshot) {
    this.actions.push({ kind, snapshot: Object.assign({}, snapshot) });
  }

  empty() {
    return this.actions.length === 0;
  }

  size() {
    return this.actions.length;
  }

  peek() {
    if (this.empty()) {
      return undefined;
    }
    return this.actions[this.actions.length - 1];
  }

  undo(store) {
    if (this.empty()) {
      return null;
    }
    const action = this.actions.pop();
    const { kind, snapshot } = action;
    const threatId = snapshot.id;
    if (kind === "ADD") {
      store.remove(threatId);
    } else if (kind === "UPDATE") {
      store.replace(threatId, makeThreat(
        snapshot.id, snapshot.severity, snapshot.confidence,
        snapshot.source, snapshot.status,
      ));
    } else if (kind === "TRIAGE") {
      const current = store.find(threatId);
      if (current !== undefined) {
        current.status = snapshot.status;
      }
    } else if (kind === "REMOVE") {
      if (store.full()) {
        this.actions.push(action);
        return "";
      }
      store.insert(makeThreat(
        snapshot.id, snapshot.severity, snapshot.confidence,
        snapshot.source, snapshot.status,
      ));
    }
    return threatId;
  }

  clear() {
    this.actions = [];
  }
}

module.exports = { History };
