"use strict";

function createJournal() {
  const snapshots = [];
  return {
    record(reg) {
      snapshots.push(reg.snapshot());
    },
    dropLast() {
      snapshots.pop();
    },
    depth() {
      return snapshots.length;
    },
    rollback(reg, count) {
      if (snapshots.length === 0) return "ERR EMPTY";
      if (count < 1 || count > snapshots.length) return `ERR RANGE n=${count}`;
      let chosen = null;
      for (let index = 0; index < count; index += 1) chosen = snapshots.pop();
      reg.restore(chosen);
      return `OK ROLLBACK restored=${count} total=${reg.size()}`;
    }
  };
}

module.exports = { createJournal };
