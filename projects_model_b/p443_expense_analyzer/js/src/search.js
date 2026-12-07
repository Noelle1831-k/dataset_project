"use strict";

const { projectRow } = require("./domain");

function buildRows(repository, category) {
  const names = category === undefined ? repository.categoryNames() : [category];
  const spends = repository.spendMap();
  const rows = [];
  for (const name of names) {
    const spend = spends[name] || 0;
    rows.push(projectRow(name, spend, repository.budgetLimit(name)));
  }
  return rows;
}

function collectLeaderboard(repository, width, category) {
  const candidates = [];
  for (const expense of repository.orderedExpenses()) {
    if (category === undefined || expense.category === category) {
      candidates.push(expense);
    }
  }
  candidates.sort((left, right) => {
    if (right.amount !== left.amount) {
      return right.amount - left.amount;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    if (left.ident > right.ident) {
      return 1;
    }
    return 0;
  });
  return candidates.slice(0, width);
}

function deriveAmounts(repository, category) {
  const values = [];
  for (const expense of repository.orderedExpenses()) {
    if (category === undefined || expense.category === category) {
      values.push(expense.amount);
    }
  }
  values.sort((left, right) => left - right);
  return values;
}

module.exports = { buildRows, collectLeaderboard, deriveAmounts };
