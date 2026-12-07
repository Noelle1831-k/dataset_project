"use strict";

const { DomainError } = require("./domain");

/** Factory for the indexed entity repository. */
function createRegistry() {
  const accounts = new Map();
  const budgets = new Map();
  const entries = new Map();
  const goals = new Map();
  const tables = { accounts, budgets, entries, goals };

  function addAccount(account) {
    if (accounts.has(account.id)) {
      throw new DomainError("DUPLICATE");
    }
    accounts.set(account.id, account);
    return account;
  }

  function putBudget(budget) {
    budgets.set(budget.cat, budget);
    return budget;
  }

  function addEntry(entry) {
    if (entries.has(entry.id)) {
      throw new DomainError("DUPLICATE");
    }
    entries.set(entry.id, entry);
    return entry;
  }

  function addGoal(goal) {
    if (goals.has(goal.id)) {
      throw new DomainError("DUPLICATE");
    }
    goals.set(goal.id, goal);
    return goal;
  }

  function lookup(collection, key) {
    const stored = tables[collection].get(key);
    return stored === undefined ? null : stored;
  }

  function account(key) {
    const stored = accounts.get(key);
    if (stored === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    return stored;
  }

  function goal(key) {
    const stored = goals.get(key);
    if (stored === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    return stored;
  }

  function categorySpend(category) {
    let total = 0;
    for (const entry of entries.values()) {
      if (entry.kind === "expense" && entry.cat === category) {
        total += entry.amt;
      }
    }
    return total;
  }

  function drop(collection, key) {
    if (!tables[collection].has(key)) {
      throw new DomainError("NOT_FOUND");
    }
    tables[collection].delete(key);
  }

  function restore(collection, key, snapshot) {
    if (snapshot === null) {
      tables[collection].delete(key);
      return;
    }
    tables[collection].set(key, snapshot);
  }

  function counters() {
    return {
      accounts: accounts.size,
      budgets: budgets.size,
      entries: entries.size,
      goals: goals.size,
    };
  }

  return {
    accounts,
    budgets,
    entries,
    goals,
    addAccount,
    putBudget,
    addEntry,
    addGoal,
    lookup,
    account,
    goal,
    categorySpend,
    drop,
    restore,
    counters,
  };
}

module.exports = { createRegistry };
