"use strict";
// State transitions with strict validation and undo recording.

const parser = require("./parser");
const { Expense } = require("./store");
const history = require("./history");

function parseNumber(token, limit, low) {
  if (token === undefined || !/^[0-9]+$/.test(token)) {
    return [null, "SYNTAX"];
  }
  const value = parser.parseUint(token, limit);
  if (value === null || value < low) {
    return [null, "ARG"];
  }
  return [value, null];
}

function addExpense(store, hist, tokens) {
  if (tokens.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const cat = tokens[2];
  if (!parser.validCat(cat)) {
    return ["ERR CAT"];
  }
  const [eid, idCode] = parseNumber(tokens[1], parser.MAX_ID, 1);
  if (idCode !== null) {
    return ["ERR " + idCode];
  }
  const [amount, amountCode] = parseNumber(tokens[3], parser.MAX_AMOUNT, 0);
  if (amountCode !== null) {
    return ["ERR " + amountCode];
  }
  const [day, dayCode] = parseNumber(tokens[4], parser.MAX_DAY, 1);
  if (dayCode !== null) {
    return ["ERR " + dayCode];
  }
  if (store.has(eid)) {
    return ["ERR DUP"];
  }
  store.put(new Expense(eid, cat, amount, day));
  history.recordAdd(hist, eid);
  return ["OK ADD " + eid];
}

function updateExpense(store, hist, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const [eid, idCode] = parseNumber(tokens[1], parser.MAX_ID, 1);
  if (idCode !== null) {
    return ["ERR " + idCode];
  }
  const [amount, amountCode] = parseNumber(tokens[2], parser.MAX_AMOUNT, 0);
  if (amountCode !== null) {
    return ["ERR " + amountCode];
  }
  const exp = store.get(eid);
  if (exp === null) {
    return ["ERR NOENT"];
  }
  const old = exp.amount;
  exp.amount = amount;
  history.recordUpdate(hist, eid, old);
  return ["OK UPD " + eid];
}

function deleteExpense(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const [eid, idCode] = parseNumber(tokens[1], parser.MAX_ID, 1);
  if (idCode !== null) {
    return ["ERR " + idCode];
  }
  const exp = store.drop(eid);
  if (exp === null) {
    return ["ERR NOENT"];
  }
  history.recordDelete(hist, exp);
  return ["OK DEL " + eid];
}

function setBudget(store, hist, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const cat = tokens[1];
  if (!parser.validCat(cat)) {
    return ["ERR CAT"];
  }
  const [limit, limitCode] = parseNumber(tokens[2], parser.MAX_AMOUNT, 0);
  if (limitCode !== null) {
    return ["ERR " + limitCode];
  }
  const previous = store.getBudget(cat);
  store.setBudget(cat, limit);
  history.recordBudget(hist, cat, previous);
  return ["OK BUDGET " + cat + " " + limit];
}

module.exports = { addExpense, updateExpense, deleteExpense, setBudget, parseNumber };
