class History {
  constructor() {
    this.entries = [];
  }

  record(kind, ident, previous) {
    this.entries.push({ kind, id: ident, old: previous });
  }

  empty() {
    return this.entries.length === 0;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }
}

function undo(store, history) {
  const entry = history.pop();
  if (entry === null) {
    return null;
  }
  if (entry.kind === "ADD") {
    store.remove(entry.id);
  } else {
    store.restore(entry.old);
  }
  return entry;
}

module.exports = { History, undo };
