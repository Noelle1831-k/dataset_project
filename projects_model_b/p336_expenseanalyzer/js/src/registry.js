"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();

  function size() {
    return items.size;
  }

  function contains(recordId) {
    return items.has(recordId);
  }

  function insert(expense) {
    if (items.has(expense.recordId)) {
      return false;
    }
    items.set(expense.recordId, expense);
    return true;
  }

  function put(expense) {
    items.set(expense.recordId, expense);
  }

  function get(recordId) {
    return items.get(recordId);
  }

  function remove(recordId) {
    const found = items.get(recordId);
    if (found === undefined) {
      return null;
    }
    items.delete(recordId);
    return found;
  }

  function records() {
    return Array.from(items.values());
  }

  function snapshot() {
    const saved = new Map();
    items.forEach((item, key) => {
      saved.set(key, domain.cloneExpense(item));
    });
    return saved;
  }

  function restore(saved) {
    items.clear();
    saved.forEach((item, key) => {
      items.set(key, domain.cloneExpense(item));
    });
  }

  function categoryTotals() {
    const totals = new Map();
    items.forEach((item) => {
      const cell = totals.get(item.category) || [0, 0];
      cell[0] += item.amount;
      cell[1] += 1;
      totals.set(item.category, cell);
    });
    return totals;
  }

  return { size, contains, insert, put, get, remove, records, snapshot, restore, categoryTotals };
}

module.exports = { createRegistry };
