"use strict";
// Stateful operations, duplicate protection and budget alert policy.

const { createExpense, createSnapshot, classifySpend } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(ident, category, amount, day) {
    if (registry.find(ident) !== null) {
      return { lines: null, error: "ERR DUPLICATE" };
    }
    const built = createExpense(ident, category, amount, day);
    if (built.error !== null) {
      return { lines: null, error: built.error };
    }
    registry.add(built.value);
    journal.record(createSnapshot("REGISTER", { ident }));
    return { lines: [`OK REGISTER ${ident}`], error: null };
  }

  function update(ident, amount, day) {
    const expense = registry.find(ident);
    if (expense === null) {
      return { lines: null, error: "ERR NOT_FOUND" };
    }
    journal.record(createSnapshot("UPDATE", {
      ident,
      amount: expense.amount,
      day: expense.day,
    }));
    registry.update(ident, amount, day);
    return { lines: [`OK UPDATE ${ident}`], error: null };
  }

  function remove(ident) {
    const expense = registry.find(ident);
    if (expense === null) {
      return { lines: null, error: "ERR NOT_FOUND" };
    }
    journal.record(createSnapshot("REMOVE", {
      ident,
      category: expense.category,
      amount: expense.amount,
      day: expense.day,
    }));
    registry.remove(ident);
    return { lines: [`OK REMOVE ${ident}`], error: null };
  }

  function setBudget(category, limitCents) {
    const oldLimit = registry.budget(category);
    journal.record(createSnapshot("BUDGET", {
      category,
      hadBudget: oldLimit !== null,
      limitCents: oldLimit === null ? 0 : oldLimit,
    }));
    registry.setBudget(category, limitCents);
    return { lines: [`OK BUDGET ${category} ${limitCents}`], error: null };
  }

  function rollback(steps) {
    if (steps > journal.size()) {
      return { lines: null, error: "ERR NO_HISTORY" };
    }
    const applied = journal.rollback(steps, registry);
    return { lines: [`OK ROLLBACK ${applied} ${journal.size()}`], error: null };
  }

  return { registry, journal, register, update, remove, setBudget, rollback };
}

function budgetAlert(registry, category) {
  const spent = registry.categoryTotal(category);
  const limit = registry.budget(category);
  const policy = classifySpend(spent, limit);
  const over = limit === null ? 0 : Math.max(0, spent - limit);
  return {
    category,
    spent,
    limit,
    status: policy.status,
    usedBps: policy.usedBps,
    over,
  };
}

module.exports = { createOperationEngine, budgetAlert };
