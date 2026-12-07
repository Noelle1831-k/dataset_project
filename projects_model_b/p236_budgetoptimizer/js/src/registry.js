"use strict";

const { restoreCategory } = require("./domain");
const { LexError } = require("./lexer");

function createRegistry() {
  const items = new Map();

  function requireCategory(name) {
    const category = items.get(name);
    if (category === undefined) {
      throw new LexError("UNKNOWN");
    }
    return category;
  }

  return {
    items,
    add(category) {
      items.set(category.name, category);
    },
    drop(name) {
      items.delete(name);
    },
    restore(snapshot) {
      const category = restoreCategory(snapshot);
      items.set(category.name, category);
    },
    require: requireCategory,
    count() {
      return items.size;
    },
    names() {
      return Array.from(items.keys()).sort();
    },
    totalBudget() {
      let total = 0;
      for (const category of items.values()) {
        total += category.budget;
      }
      return total;
    },
    totalSpent() {
      let total = 0;
      for (const category of items.values()) {
        total += category.spent;
      }
      return total;
    },
    totalExpenses() {
      let total = 0;
      for (const category of items.values()) {
        total += category.count;
      }
      return total;
    },
    overCount() {
      let total = 0;
      for (const category of items.values()) {
        if (category.spent > category.budget) {
          total += 1;
        }
      }
      return total;
    },
    budgets() {
      const values = [];
      for (const category of items.values()) {
        values.push(category.budget);
      }
      return values.sort((left, right) => left - right);
    },
  };
}

module.exports = { createRegistry };
