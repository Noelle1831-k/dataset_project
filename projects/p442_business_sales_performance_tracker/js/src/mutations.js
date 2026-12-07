"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function doAdd(ledger, tokens) {
  if (parser.arity(tokens) !== 6) {
    return "ERR SYNTAX";
  }
  const sidCheck = parser.checkIdent(tokens[1]);
  if (sidCheck[0] !== "OK") {
    return sidCheck[0];
  }
  const repCheck = parser.checkIdent(tokens[2]);
  if (repCheck[0] !== "OK") {
    return repCheck[0];
  }
  const regionCheck = parser.checkIdent(tokens[3]);
  if (regionCheck[0] !== "OK") {
    return regionCheck[0];
  }
  const amountCheck = parser.checkAmount(tokens[4]);
  if (amountCheck[0] !== "OK") {
    return amountCheck[0];
  }
  const unitsCheck = parser.checkUnits(tokens[5]);
  if (unitsCheck[0] !== "OK") {
    return unitsCheck[0];
  }
  const monthCheck = parser.checkMonth(tokens[6], false);
  if (monthCheck[0] !== "OK") {
    return monthCheck[0];
  }
  const sid = sidCheck[1];
  if (store.lookup(ledger, sid) !== null) {
    return "ERR DUP";
  }
  if (store.saleCount(ledger) >= store.MAX_SALES) {
    return "ERR FULL";
  }
  const rec = store.makeSale(
    sid,
    repCheck[1],
    regionCheck[1],
    amountCheck[1],
    unitsCheck[1],
    monthCheck[1]
  );
  store.insertSale(ledger, rec);
  history.record(ledger, "ADD", sid, null);
  return "OK ADD " + sid;
}

function doUpdate(ledger, tokens) {
  if (parser.arity(tokens) !== 3) {
    return "ERR SYNTAX";
  }
  const sidCheck = parser.checkIdent(tokens[1]);
  if (sidCheck[0] !== "OK") {
    return sidCheck[0];
  }
  const amountCheck = parser.checkAmount(tokens[2]);
  if (amountCheck[0] !== "OK") {
    return amountCheck[0];
  }
  const unitsCheck = parser.checkUnits(tokens[3]);
  if (unitsCheck[0] !== "OK") {
    return unitsCheck[0];
  }
  const sid = sidCheck[1];
  const rec = store.lookup(ledger, sid);
  if (rec === null) {
    return "ERR NOTFOUND";
  }
  const before = { amount: rec.amount, units: rec.units };
  rec.amount = amountCheck[1];
  rec.units = unitsCheck[1];
  history.record(ledger, "UPDATE", sid, before);
  return "OK UPDATE " + sid;
}

function doDel(ledger, tokens) {
  if (parser.arity(tokens) !== 1) {
    return "ERR SYNTAX";
  }
  const sidCheck = parser.checkIdent(tokens[1]);
  if (sidCheck[0] !== "OK") {
    return sidCheck[0];
  }
  const rec = store.eraseSale(ledger, sidCheck[1]);
  if (rec === null) {
    return "ERR NOTFOUND";
  }
  history.record(ledger, "DEL", sidCheck[1], rec);
  return "OK DEL " + sidCheck[1];
}

function doGoal(ledger, tokens) {
  if (parser.arity(tokens) !== 2) {
    return "ERR SYNTAX";
  }
  const repCheck = parser.checkIdent(tokens[1]);
  if (repCheck[0] !== "OK") {
    return repCheck[0];
  }
  const targetCheck = parser.checkAmount(tokens[2], parser.GOAL_MAX);
  if (targetCheck[0] !== "OK") {
    return targetCheck[0];
  }
  const rep = repCheck[1];
  let before = null;
  if (store.hasGoal(ledger, rep)) {
    before = { target: store.getGoal(ledger, rep) };
  }
  store.setGoal(ledger, rep, targetCheck[1]);
  history.record(ledger, "GOAL", rep, before);
  return "OK GOAL " + rep;
}

module.exports = { doAdd, doUpdate, doDel, doGoal };
