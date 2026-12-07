class HistoryEntry {
  constructor(action, before, qid) {
    this.action = action;
    this.before = before;
    this.qid = qid;
  }
}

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

  record(action, before, qid) {
    this.entries.push(new HistoryEntry(action, before, qid));
  }

  undo(store) {
    if (this.entries.length === 0) {
      return [null, null, "NO_UNDO"];
    }
    const entry = this.entries.pop();
    if (entry.action === "ADD") {
      store.remove(entry.qid);
      return [entry.action, entry.qid, null];
    }
    if (entry.action === "UPDATE" || entry.action === "DELETE") {
      store.put(entry.before);
      return [entry.action, entry.qid, null];
    }
    return [null, null, "NO_UNDO"];
  }
}

module.exports = { HistoryEntry, History };
