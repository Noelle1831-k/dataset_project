"use strict";

// State transitions: create, replace, delete, budget and undo.

const { parseAmount, parseCategory, parseDate, parseId } = require("./parser");
const { push, pop, applyInverse } = require("./history");

function cmdAdd(store, args) {
  if (args.length !== 4) {
    return "ERR ARG_COUNT";
  }
  const eid = parseId(args[0]);
  if (eid === null) {
    return "ERR ID";
  }
  const cat = parseCategory(args[1]);
  if (cat === null) {
    return "ERR CAT";
  }
  const amount = parseAmount(args[2]);
  if (amount === null) {
    return "ERR AMOUNT";
  }
  const date = parseDate(args[3]);
  if (date === null) {
    return "ERR DATE";
  }
  if (store.has(eid)) {
    return "ERR DUP";
  }
  store.put(eid, cat, amount, date);
  push(store, { kind: "ADD", id: eid });
  return "OK ADD " + eid;
}

function cmdUpdate(store, args) {
  if (args.length !== 4) {
    return "ERR ARG_COUNT";
  }
  const eid = parseId(args[0]);
  if (eid === null) {
    return "ERR ID";
  }
  const cat = parseCategory(args[1]);
  if (cat === null) {
    return "ERR CAT";
  }
  const amount = parseAmount(args[2]);
  if (amount === null) {
    return "ERR AMOUNT";
  }
  const date = parseDate(args[3]);
  if (date === null) {
    return "ERR DATE";
  }
  if (!store.has(eid)) {
    return "ERR NOT_FOUND";
  }
  const previous = store.get(eid);
  store.put(eid, cat, amount, date);
  push(store, {
    kind: "UPDATE",
    id: eid,
    cat: previous.cat,
    amount: previous.amount,
    date: previous.date,
  });
  return "OK UPDATE " + eid;
}

function cmdDel(store, args) {
  if (args.length !== 1) {
    return "ERR ARG_COUNT";
  }
  const eid = parseId(args[0]);
  if (eid === null) {
    return "ERR ID";
  }
  if (!store.has(eid)) {
    return "ERR NOT_FOUND";
  }
  const previous = store.get(eid);
  store.remove(eid);
  push(store, {
    kind: "DEL",
    id: eid,
    cat: previous.cat,
    amount: previous.amount,
    date: previous.date,
  });
  return "OK DEL " + eid;
}

function cmdBudget(store, args) {
  if (args.length !== 2) {
    return "ERR ARG_COUNT";
  }
  const cat = parseCategory(args[0]);
  if (cat === null) {
    return "ERR CAT";
  }
  const limit = parseAmount(args[1]);
  if (limit === null) {
    return "ERR AMOUNT";
  }
  const had = store.hasBudget(cat);
  const previous = store.budgetOf(cat);
  store.setBudget(cat, limit);
  push(store, { kind: "BUDGET", cat, had, prev: previous });
  return "OK BUDGET " + cat + " " + String(limit);
}

function cmdUndo(store, args) {
  if (args.length !== 0) {
    return "ERR ARG_COUNT";
  }
  const record = pop(store);
  if (record === null) {
    return "ERR UNDO_EMPTY";
  }
  applyInverse(store, record);
  return "OK UNDO " + record.kind;
}

module.exports = { cmdAdd, cmdUpdate, cmdDel, cmdBudget, cmdUndo };
