"use strict";

// Indexed summary repository with deterministic aggregate counters.

function createRegistry() {
  return {
    items: new Map(),
    adds: 0,
    updates: 0,
    removes: 0,

    contains(sid) {
      return this.items.has(sid);
    },

    get(sid) {
      return this.items.has(sid) ? this.items.get(sid) : undefined;
    },

    insert(summary) {
      const created = !this.items.has(summary.sid);
      this.items.set(summary.sid, summary);
      if (created) {
        this.adds += 1;
      }
      return created;
    },

    remove(sid) {
      if (!this.items.has(sid)) {
        return false;
      }
      this.items.delete(sid);
      this.removes += 1;
      return true;
    },

    count() {
      return this.items.size;
    },

    records() {
      const keys = Array.from(this.items.keys()).sort();
      const ordered = [];
      for (const sid of keys) {
        ordered.push(this.items.get(sid));
      }
      return ordered;
    },
  };
}

module.exports = { createRegistry };
