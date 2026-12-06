"use strict";
const parser = require("./parser");
const store = require("./store");

function add(state, history, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const id = parser.parseInteger(args[0], 1, parser.MAX_ID);
  const amount = parser.parseInteger(args[3], 0, parser.MAX_AMOUNT);
  const day = parser.parseInteger(args[4], 1, parser.MAX_DAY);
  if (id === null || amount === null || day === null) {
    return "ERR ARG";
  }
  if (!parser.validKind(args[1]) || !parser.validCategory(args[2])) {
    return "ERR ARG";
  }
  if (state.findTxn(id) !== undefined) {
    return "ERR ID_EXISTS";
  }
  if (state.txns.length >= store.MAX_TXNS) {
    return "ERR CAPACITY";
  }
  history.record(state);
  state.addTxn(id, args[1], args[2], amount, day);
  return "OK ADD " + id;
}

function update(state, history, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const id = parser.parseInteger(args[0], 1, parser.MAX_ID);
  const amount = parser.parseInteger(args[1], 0, parser.MAX_AMOUNT);
  const day = parser.parseInteger(args[2], 1, parser.MAX_DAY);
  if (id === null || amount === null || day === null) {
    return "ERR ARG";
  }
  const txn = state.findTxn(id);
  if (txn === undefined) {
    return "ERR ID_NOT_FOUND";
  }
  history.record(state);
  txn.amount = amount;
  txn.day = day;
  return "OK UPDATE " + id;
}

function remove(state, history, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const id = parser.parseInteger(args[0], 1, parser.MAX_ID);
  if (id === null) {
    return "ERR ARG";
  }
  const txn = state.findTxn(id);
  if (txn === undefined) {
    return "ERR ID_NOT_FOUND";
  }
  history.record(state);
  state.txns = state.txns.filter((row) => row.id !== id);
  return "OK DEL " + id;
}

function budget(state, history, args) {
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  if (!parser.validCategory(args[0])) {
    return "ERR ARG";
  }
  const limit = parser.parseInteger(args[1], 0, parser.MAX_AMOUNT);
  if (limit === null) {
    return "ERR ARG";
  }
  const current = state.findBudget(args[0]);
  if (current === undefined && state.budgets.length >= store.MAX_BUDGETS) {
    return "ERR CAPACITY";
  }
  history.record(state);
  if (current === undefined) {
    state.addBudget(args[0], limit);
  } else {
    current.limit = limit;
  }
  return "OK BUDGET " + args[0] + " " + limit;
}

module.exports = { add, update, remove, budget };
