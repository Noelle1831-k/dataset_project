// Stateful operations with atomic mutation policy.
"use strict";

const { createExpense, isOverBudget } = require("./domain");
const { CommandError } = require("./lexer");

function createOperationEngine(registry, journal) {
  function commit(action) {
    journal.record(registry);
    action();
    registry.bumpRevision();
  }

  function register(expenseId, category, amountCents) {
    if (registry.contains(expenseId)) {
      throw new CommandError("DUPLICATE");
    }
    const record = createExpense(expenseId, category, amountCents, registry.revision + 1);
    commit(() => registry.add(record));
    return `OK REGISTER id=${expenseId} category=${category} amount_cents=${amountCents} count=${registry.activeCount()}`;
  }

  function update(expenseId, amountCents, category) {
    const old = registry.requireExpense(expenseId);
    const nextCategory = category === undefined ? old.category : category;
    const nextRecord = createExpense(expenseId, nextCategory, amountCents, registry.revision + 1);
    commit(() => registry.add(nextRecord));
    return `OK UPDATE id=${expenseId} amount_cents=${amountCents} category=${nextCategory} count=${registry.activeCount()}`;
  }

  function remove(expenseId) {
    registry.requireExpense(expenseId);
    commit(() => registry.remove(expenseId));
    return `OK REMOVE id=${expenseId} count=${registry.activeCount()}`;
  }

  function budget(category, limitCents) {
    commit(() => registry.setBudget(category, limitCents));
    const spend = registry.spendFor(category);
    const over = isOverBudget(spend, limitCents) ? 1 : 0;
    return `OK BUDGET category=${category} limit_cents=${limitCents} spend_cents=${spend} over_budget=${over}`;
  }

  function rollback(steps) {
    const actual = journal.rollback(registry, steps);
    return `ROLLBACK restored=${actual} rev=${registry.revision} count=${registry.activeCount()}`;
  }

  return { register, update, remove, budget, rollback };
}

module.exports = { createOperationEngine };
