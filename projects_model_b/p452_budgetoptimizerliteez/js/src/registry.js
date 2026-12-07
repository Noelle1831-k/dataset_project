"use strict";

const { cloneBudget } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(budget) {
    if (items.has(budget.id)) {
      return false;
    }
    items.set(budget.id, budget);
    return true;
  }

  function get(ident) {
    const budget = items.get(ident);
    return budget === undefined ? null : budget;
  }

  function erase(ident) {
    items.delete(ident);
  }

  function markRemoved(ident) {
    const budget = get(ident);
    if (budget === null || !budget.active) {
      return false;
    }
    budget.active = false;
    return true;
  }

  function restore(snapshot) {
    const restored = cloneBudget(snapshot);
    restored.active = true;
    items.set(restored.id, restored);
  }

  function active() {
    return Array.from(items.values()).filter((budget) => budget.active);
  }

  function removedCount() {
    let count = 0;
    for (const budget of items.values()) {
      if (!budget.active) {
        count += 1;
      }
    }
    return count;
  }

  return { add, get, erase, markRemoved, restore, active, removedCount };
}

module.exports = { createRegistry };
