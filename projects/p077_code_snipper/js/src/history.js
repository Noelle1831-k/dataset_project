"use strict";

const { Snippet } = require("./store");

const HISTORY_LIMIT = 256;

class History {
  constructor() {
    this.entries = [];
  }

  size() {
    return this.entries.length;
  }

  push(entry) {
    this.entries.push(entry);
    while (this.entries.length > HISTORY_LIMIT) {
      this.entries.shift();
    }
  }

  recordAdd(id) {
    this.push({ kind: "add", id: id, before: null });
  }

  recordUpdate(id, before) {
    this.push({ kind: "update", id: id, before: before });
  }

  recordDelete(id, before) {
    this.push({ kind: "delete", id: id, before: before });
  }

  restore(store, entry) {
    store.remove(entry.id);
    if (entry.before === null) {
      return;
    }
    const before = entry.before;
    const snippet = new Snippet(before.id, before.lang, before.tags,
      before.body, before.title);
    snippet.revs = before.revs;
    store.put(snippet);
  }

  undo(store, count) {
    let applied = 0;
    while (applied < count && this.entries.length > 0) {
      const entry = this.entries.pop();
      this.restore(store, entry);
      applied += 1;
    }
    return applied;
  }
}

module.exports = { History: History, HISTORY_LIMIT: HISTORY_LIMIT };
