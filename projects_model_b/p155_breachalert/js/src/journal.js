"use strict";
// Full-state transaction journal for deterministic rollback.

class JournalLog {
  constructor() {
    this.entries = [];
  }

  record(registry) {
    this.entries.push(registry.snapshot());
  }

  length() {
    return this.entries.length;
  }

  rollback(registry, steps) {
    if (steps < 0 || steps > this.entries.length) return false;
    if (steps > 0) {
      const target = this.entries[this.entries.length - steps];
      registry.restore(target);
      this.entries.splice(this.entries.length - steps, steps);
    }
    return true;
  }

  clear() {
    this.entries = [];
  }
}

module.exports = { JournalLog };
