"use strict";

const MAX_DEPTH = 64;

function createJournal(depth) {
  const limit = depth || MAX_DEPTH;
  return {
    depth: limit,
    entries: [],

    capture(registry) {
      this.entries.push(registry.snapshot());
      if (this.entries.length > this.depth) {
        this.entries.shift();
      }
    },

    size() {
      return this.entries.length;
    },

    peekTurn() {
      if (this.entries.length === 0) {
        return -1;
      }
      const camp = this.entries[this.entries.length - 1].campaign;
      return camp === null ? -1 : camp.turn;
    },

    replay(registry, steps) {
      if (this.entries.length === 0) {
        return { ok: false, code: "ERR EMPTY", turn: 0 };
      }
      if (steps > this.entries.length) {
        return { ok: false, code: "ERR EMPTY depth=" + this.entries.length, turn: 0 };
      }
      const target = this.entries[this.entries.length - steps];
      registry.restore(target);
      for (let i = 0; i < steps; i += 1) {
        this.entries.pop();
      }
      const camp = target.campaign;
      const turn = camp === null ? 0 : camp.turn;
      return { ok: true, code: "", turn };
    }
  };
}

module.exports = { MAX_DEPTH, createJournal };
