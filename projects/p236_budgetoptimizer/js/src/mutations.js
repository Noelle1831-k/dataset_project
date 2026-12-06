"use strict";

const P = require("./parser");
const { Entry } = require("./store");
const history = require("./history");

function doIncome(state, toks) {
  const ident = toks[1];
  if (!P.validId(ident)) {
    return P.ERR_DOMAIN;
  }
  const cents = P.toCents(toks[2]);
  if (cents === null) {
    return P.ERR_SYNTAX;
  }
  if (cents < 0 || cents > P.MAX_CENTS) {
    return P.ERR_DOMAIN;
  }
  if (state.get(ident) !== undefined) {
    return P.ERR_DUP;
  }
  state.add(new Entry(ident, "IN", "-", cents));
  history.recordAdd(state, "INCOME", ident);
  return "OK INCOME " + ident;
}

function doExpense(state, toks) {
  const ident = toks[1];
  const cat = toks[2];
  if (!P.validId(ident) || !P.validCat(cat)) {
    return P.ERR_DOMAIN;
  }
  const cents = P.toCents(toks[3]);
  if (cents === null) {
    return P.ERR_SYNTAX;
  }
  if (cents <= 0 || cents > P.MAX_CENTS) {
    return P.ERR_DOMAIN;
  }
  if (state.get(ident) !== undefined) {
    return P.ERR_DUP;
  }
  state.add(new Entry(ident, "OUT", cat, cents));
  history.recordAdd(state, "EXPENSE", ident);
  return "OK EXPENSE " + ident;
}

function doDel(state, toks) {
  const ident = toks[1];
  if (state.get(ident) === undefined) {
    return P.ERR_MISSING;
  }
  const old = state.remove(ident);
  history.recordDelete(state, old);
  return "OK DEL " + ident;
}

function doSetGoal(state, toks) {
  const cat = toks[1];
  if (!P.validCat(cat)) {
    return P.ERR_DOMAIN;
  }
  const cents = P.toCents(toks[2]);
  if (cents === null) {
    return P.ERR_SYNTAX;
  }
  if (cents <= 0 || cents > P.MAX_CENTS) {
    return P.ERR_DOMAIN;
  }
  const prev = state.goals.has(cat) ? state.goals.get(cat) : undefined;
  state.goals.set(cat, cents);
  history.recordGoal(state, cat, prev);
  return "OK GOAL " + cat + " " + cents;
}

module.exports = { doIncome, doExpense, doDel, doSetGoal };
