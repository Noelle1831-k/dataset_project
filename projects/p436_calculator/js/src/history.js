'use strict';

class History {
  constructor() {
    this.entries = [];
    this.seq = 0;
  }

  record(kind, name, existed, previous) {
    this.seq += 1;
    const entry = {
      seq: this.seq,
      kind,
      name,
      existed,
      prev: previous === null || previous === undefined ? 0 : previous,
      text: '',
    };
    this.entries.push(entry);
    return entry;
  }

  annotate(text) {
    if (this.entries.length === 0) {
      return false;
    }
    this.entries[this.entries.length - 1].text = text;
    return true;
  }

  size() {
    return this.entries.length;
  }

  tail(limit) {
    const total = this.entries.length;
    if (total === 0 || limit <= 0) {
      return [];
    }
    const start = Math.max(0, total - limit);
    return this.entries.slice(start);
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  undo(store) {
    const entry = this.pop();
    if (entry === null) {
      return { ok: false, kind: '', name: '' };
    }
    if (entry.existed) {
      store.put(entry.name, entry.prev);
    } else {
      store.remove(entry.name);
    }
    return { ok: true, kind: entry.kind, name: entry.name };
  }
}

module.exports = { History };
