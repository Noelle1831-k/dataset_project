"use strict";

function createJournal() {
  const transactions = [];

  return {
    record(kind, before, after) {
      transactions.push({ kind, before, after });
    },
    last(index) {
      if (index < 0 || index >= transactions.length) return undefined;
      return transactions[index];
    },
    rollback(registry, count) {
      if (transactions.length === 0) return 0;
      const steps = Math.min(count, transactions.length);
      const start = transactions.length - steps;
      for (let index = transactions.length - 1; index >= start; index -= 1) {
        const tx = transactions[index];
        if (tx.kind === "register") {
          if (registry.find(tx.after.id) !== undefined) registry.remove(tx.after.id);
        } else {
          registry.restore(tx.before);
        }
      }
      transactions.splice(start, steps);
      return steps;
    },
    size() { return transactions.length; },
    clear() { transactions.length = 0; },
  };
}

module.exports = { createJournal };
