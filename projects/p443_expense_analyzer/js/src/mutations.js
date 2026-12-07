"use strict";

// State transitions that also record inverse actions for undo.
const storeLib = require("./store");

function addExpense(store, id, category, amount, day, stack) {
  if (storeLib.getItem(store, id) !== null) {
    return "ERR DUP_ID";
  }
  const item = storeLib.makeExpense(id, category, amount, day);
  storeLib.putItem(store, item);
  stack.push({ kind: "del", payload: { id } });
  return "OK ADD " + id;
}

function updateExpense(store, id, amount, day, stack) {
  const old = storeLib.getItem(store, id);
  if (old === null) {
    return "ERR NO_ID";
  }
  const updated = { id: old.id, category: old.category, amount, day };
  storeLib.putItem(store, updated);
  stack.push({ kind: "restore", payload: { id, amount: old.amount, day: old.day } });
  return "OK UPDATE " + id;
}

function delExpense(store, id, stack) {
  const old = storeLib.dropItem(store, id);
  if (old === null) {
    return "ERR NO_ID";
  }
  stack.push({
    kind: "recreate",
    payload: { id: old.id, category: old.category, amount: old.amount, day: old.day },
  });
  return "OK DEL " + id;
}

function setCategoryBudget(store, category, cents, stack) {
  const prev = storeLib.setBudget(store, category, cents);
  stack.push({ kind: "rebudget", payload: { category, cents: prev } });
  return "OK BUDGET " + category + " " + cents;
}

function restoreAction(store, action) {
  const kind = action.kind;
  const p = action.payload;
  if (kind === "del") {
    storeLib.dropItem(store, p.id);
  } else if (kind === "recreate") {
    storeLib.putItem(store, storeLib.makeExpense(p.id, p.category, p.amount, p.day));
  } else if (kind === "restore") {
    const current = storeLib.getItem(store, p.id);
    if (current !== null) {
      current.amount = p.amount;
      current.day = p.day;
      storeLib.putItem(store, current);
    }
  } else if (kind === "rebudget") {
    storeLib.setBudget(store, p.category, p.cents);
  }
  return true;
}

module.exports = {
  addExpense,
  updateExpense,
  delExpense,
  setCategoryBudget,
  restoreAction,
};
