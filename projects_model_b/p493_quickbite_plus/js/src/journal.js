"use strict";

function createJournal() {
  const history = [];
  let rollbackCount = 0;
  return {
    record(snapshot) {
      history.push(snapshot);
    },
    size() {
      return history.length;
    },
    rollbacks() {
      return rollbackCount;
    },
    rollback(reg, steps) {
      if (history.length === 0 || steps <= 0) return 0;
      const actual = Math.min(steps, history.length);
      for (let index = 0; index < actual; index += 1) {
        reg.restore(history.pop());
      }
      rollbackCount += 1;
      return actual;
    },
    peek() {
      return history.length > 0 ? history[history.length - 1] : null;
    },
  };
}

function journalBrief(journal) {
  return [journal.size(), journal.rollbacks()];
}

module.exports = { createJournal, journalBrief };
