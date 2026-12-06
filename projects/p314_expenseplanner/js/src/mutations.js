"use strict";

const { Expense } = require("./store");
const history = require("./history");

function add(store, command, undoLog) {
  if (store.contains(command.id)) {
    return "ERR DUP_ID";
  }
  const expense = new Expense(command.id, command.category,
    command.amount, command.day);
  history.recordAdd(undoLog, expense);
  store.add(expense);
  return "OK ADD " + command.id;
}

function update(store, command, undoLog) {
  const current = store.get(command.id);
  if (current === null) {
    return "ERR NOT_FOUND";
  }
  history.recordUpdate(undoLog, current);
  const replacement = new Expense(command.id, command.category,
    command.amount, command.day);
  store.replace(replacement);
  return "OK UPDATE " + command.id;
}

function remove(store, command, undoLog) {
  const current = store.get(command.id);
  if (current === null) {
    return "ERR NOT_FOUND";
  }
  history.recordDelete(undoLog, current);
  store.remove(command.id);
  return "OK DELETE " + command.id;
}

function budget(store, command, undoLog) {
  const oldLimit = store.getBudget(command.category);
  const hadBudget = store.hasBudget(command.category);
  history.recordBudget(undoLog, command.category, oldLimit, hadBudget);
  store.setBudget(command.category, command.limit);
  return "OK BUDGET " + command.category + " " + command.limit;
}

module.exports = { add, update, remove, budget };
