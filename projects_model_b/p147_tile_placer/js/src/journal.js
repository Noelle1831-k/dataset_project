"use strict";

const { LexError } = require("./lexer");

function createJournal() {
  return {
    entries: [],

    record(registry, action, detail) {
      this.entries.push({
        action,
        detail,
        before: registry.snapshot(),
      });
    },

    count() {
      return this.entries.length;
    },

    rollback(registry, steps) {
      if (steps < 0 || steps > this.entries.length) {
        throw new LexError("RANGE");
      }
      let remaining = steps;
      while (remaining > 0) {
        const entry = this.entries.pop();
        registry.restore(entry.before);
        remaining -= 1;
      }
      registry.rollbacks += 1;
      return steps;
    },

    lastAction() {
      if (this.entries.length === 0) {
        return "NONE";
      }
      return this.entries[this.entries.length - 1].action;
    },

    clear() {
      this.entries = [];
    },
  };
}

module.exports = { createJournal };
