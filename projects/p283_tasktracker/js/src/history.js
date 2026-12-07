"use strict";

class History {
  constructor() {
    this.entries = [];
  }

  record(action, before, taskId) {
    const saved = before === null ? null : before.clone();
    this.entries.push({ action, before: saved, taskId });
  }

  empty() {
    return this.entries.length === 0;
  }

  undo(store, parts) {
    if (parts.length !== 1) {
      return "ERR ARGS";
    }
    if (this.empty()) {
      return "ERR NO_HISTORY";
    }
    const entry = this.entries.pop();
    if (entry.action === "ADD") {
      store.remove(entry.taskId);
    } else if (entry.before !== null) {
      store.insert(entry.before.clone());
    }
    return "OK UNDO " + entry.action + " " + entry.taskId;
  }
}

module.exports = { History };
