"use strict";

const { buildExpense } = require("./domain");

function createJournal() {
  const entries = [];

  function recordRegister(ident) {
    entries.push({ kind: "REGISTER", key: ident, hadPrev: false });
  }

  function recordUpdate(previous) {
    entries.push({
      kind: "UPDATE",
      key: previous.ident,
      hadPrev: true,
      category: previous.category,
      amount: previous.amount,
    });
  }

  function recordRemove(previous) {
    entries.push({
      kind: "REMOVE",
      key: previous.ident,
      hadPrev: true,
      category: previous.category,
      amount: previous.amount,
    });
  }

  function recordBudget(category, oldLimit) {
    entries.push({
      kind: "BUDGET",
      key: category,
      hadPrev: oldLimit >= 0,
      limit: Math.max(oldLimit, 0),
    });
  }

  function rewind(repository, steps) {
    const actual = Math.min(steps, entries.length);
    let remaining = actual;
    while (remaining > 0) {
      const entry = entries.pop();
      if (entry.kind === "REGISTER") {
        repository.deleteExpense(entry.key);
      } else if (entry.kind === "UPDATE" || entry.kind === "REMOVE") {
        repository.replaceExpense(
          buildExpense(entry.key, entry.category, entry.amount)
        );
      } else if (entry.kind === "BUDGET") {
        if (entry.hadPrev) {
          repository.setBudget(entry.key, entry.limit);
        } else {
          repository.clearBudget(entry.key);
        }
      }
      remaining -= 1;
    }
    return actual;
  }

  return { recordRegister, recordUpdate, recordRemove, recordBudget, rewind };
}

module.exports = { createJournal };
