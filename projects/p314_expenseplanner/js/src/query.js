"use strict";

function collect(store, category, start, end) {
  const result = [];
  const matchAll = category === "ALL";
  for (const expense of store.allExpenses()) {
    if (expense.day < start || expense.day > end) {
      continue;
    }
    if (!matchAll && expense.category !== category) {
      continue;
    }
    result.push(expense);
  }
  return result;
}

function orderForQuery(expenses) {
  return expenses.sort((left, right) => {
    if (left.day !== right.day) {
      return left.day - right.day;
    }
    if (left.amount !== right.amount) {
      return right.amount - left.amount;
    }
    return left.id - right.id;
  });
}

function formatExpense(expense) {
  return "EXP " + expense.id + " " + expense.category + " " +
    expense.amount + " " + expense.day;
}

function runQuery(store, command) {
  const ordered = orderForQuery(collect(store, command.category,
    command.start, command.end));
  const lines = ["OK " + ordered.length];
  for (const expense of ordered) {
    lines.push(formatExpense(expense));
  }
  return lines;
}

module.exports = { collect, orderForQuery, formatExpense, runQuery };
