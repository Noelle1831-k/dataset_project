const MAX_HISTORY = 64;

class HistoryEntry {
  constructor(snapshot, label, docId) {
    this.snapshot = snapshot;
    this.label = label;
    this.docId = docId;
  }
}

class History {
  constructor(limit = MAX_HISTORY) {
    this.limit = limit;
    this.entries = [];
  }

  record(store, label, docId) {
    if (this.limit < 1) {
      return;
    }
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push(new HistoryEntry(store.snapshot(), label, docId));
  }

  undo(store) {
    if (this.entries.length === 0) {
      return "ERR EMPTY";
    }
    const entry = this.entries.pop();
    store.restore(entry.snapshot);
    return `OK UNDO ${entry.label} ${entry.docId}`;
  }

  depth() {
    return this.entries.length;
  }
}

module.exports = { MAX_HISTORY, History };
