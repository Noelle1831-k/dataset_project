"use strict";
// Append-only inverse snapshots and last-in-first-out rollback replay.

function createJournal() {
  const entries = [];

  function record(snapshot) {
    entries.push(snapshot);
  }

  function size() {
    return entries.length;
  }

  function applySnapshot(snapshot, registry) {
    if (snapshot.action === "REGISTER") {
      registry.remove(snapshot.ident);
      return;
    }
    if (snapshot.action === "UPDATE") {
      registry.update(snapshot.ident, snapshot.amount, snapshot.day);
      return;
    }
    if (snapshot.action === "REMOVE") {
      registry.restore({
        ident: snapshot.ident,
        category: snapshot.category,
        amount: snapshot.amount,
        day: snapshot.day,
      });
      return;
    }
    if (snapshot.action === "BUDGET") {
      if (snapshot.hadBudget) {
        registry.setBudget(snapshot.category, snapshot.limitCents);
      } else {
        registry.dropBudget(snapshot.category);
      }
    }
  }

  function rollback(steps, registry) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const snapshot = entries.pop();
      applySnapshot(snapshot, registry);
      applied += 1;
    }
    return applied;
  }

  return { entries, record, size, rollback };
}

module.exports = { createJournal };
