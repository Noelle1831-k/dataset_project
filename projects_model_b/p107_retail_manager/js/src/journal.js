"use strict";

const { DomainError } = require("./domain");

function createJournal() {
  return {
    snapshots: [],
    cursor: -1,

    reset(state, registry) {
      this.snapshots = [{ state: state.clone(), registry: registry.clone() }];
      this.cursor = 0;
    },

    commit(state, registry) {
      this.snapshots.splice(this.cursor + 1);
      this.snapshots.push({ state: state.clone(), registry: registry.clone() });
      this.cursor = this.snapshots.length - 1;
    },

    rollback(steps) {
      if (this.cursor <= 0) throw new DomainError("EMPTY");
      if (steps > this.cursor) throw new DomainError("RANGE");
      this.cursor -= steps;
      const snapshot = this.snapshots[this.cursor];
      return { state: snapshot.state.clone(), registry: snapshot.registry.clone() };
    },
  };
}

module.exports = { createJournal };
