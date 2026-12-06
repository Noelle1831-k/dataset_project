"use strict";

const { collect, formatExpense } = require("./query");

function rankLess(left, right) {
  if (left.amount !== right.amount) {
    return left.amount > right.amount;
  }
  if (left.day !== right.day) {
    return left.day < right.day;
  }
  return left.id < right.id;
}

function orderTop(expenses) {
  const ordered = [];
  for (const item of expenses) {
    let position = 0;
    while (position < ordered.length) {
      if (rankLess(item, ordered[position])) {
        break;
      }
      position += 1;
    }
    ordered.splice(position, 0, item);
  }
  return ordered;
}

function selectTop(expenses, count) {
  const ordered = orderTop(expenses);
  const selected = [];
  let index = 0;
  while (index < ordered.length && index < count) {
    selected.push(ordered[index]);
    index += 1;
  }
  return selected;
}

function runTop(store, command) {
  const candidates = collect(store, "ALL", command.start, command.end);
  const selected = selectTop(candidates, command.k);
  const lines = ["TOP " + selected.length];
  for (const expense of selected) {
    lines.push(formatExpense(expense));
  }
  return lines;
}

module.exports = { rankLess, orderTop, selectTop, runTop };
