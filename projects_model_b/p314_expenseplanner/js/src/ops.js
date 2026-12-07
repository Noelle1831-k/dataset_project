"use strict";

const domain = require("./domain");

function createOps(registry, journal) {
  function setBudget(period, limit) {
    const hasOld = registry.budgetFor(period) !== null;
    const oldLimit = registry.budgetFor(period);
    journal.recordBudget(period, hasOld, oldLimit);
    registry.setBudget(period, limit);
    return `OK BUDGET ${period} ${limit}`;
  }

  function add(expense) {
    if (!domain.invariantsHold(expense)) {
      return "ERR RANGE invariant";
    }
    if (registry.get(expense.ident) !== undefined) {
      return `ERR DUPLICATE ${expense.ident}`;
    }
    journal.recordAdd(expense);
    registry.put(expense);
    return `OK ADD ${expense.ident}`;
  }

  function update(ident, amount, day, category, essential) {
    const old = registry.get(ident);
    if (old === undefined) {
      return `ERR NOTFOUND ${ident}`;
    }
    const candidate = domain.makeExpense(ident, old.period, category, amount, day, essential);
    if (!domain.invariantsHold(candidate)) {
      return "ERR RANGE invariant";
    }
    journal.recordUpdate(old);
    registry.put(candidate);
    return `OK UPDATE ${ident}`;
  }

  function remove(ident) {
    const old = registry.get(ident);
    if (old === undefined) {
      return `ERR NOTFOUND ${ident}`;
    }
    journal.recordRemove(old);
    registry.drop(ident);
    return `OK REMOVE ${ident}`;
  }

  return { setBudget, add, update, remove };
}

module.exports = { createOps };
