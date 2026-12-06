"use strict";
// State transitions for create / update / delete with invariant checks.
const { parseId, parseName, parseDate, parseAmount, parseCategory } = require("./parser");

function applyAdd(store, history, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const rid = parseId(args[0]);
  if (rid === null) {
    return "ERR ID";
  }
  const date = parseDate(args[1]);
  if (date === null) {
    return "ERR DATE";
  }
  const merchant = parseName(args[2]);
  if (merchant === null) {
    return "ERR NAME";
  }
  const amount = parseAmount(args[3]);
  if (amount === null) {
    return "ERR AMOUNT";
  }
  const category = parseCategory(args[4], false);
  if (category === null) {
    return "ERR NAME";
  }
  if (store.has(rid)) {
    return "ERR DUP";
  }
  if (store.full()) {
    return "ERR CAPACITY";
  }
  const receipt = store.insertNew(rid, date, merchant, amount, category);
  history.recordAdd(receipt);
  return "OK ADD " + rid;
}

function parseFieldValue(field, value) {
  if (field === "amount") {
    return { code: "ERR AMOUNT", value: parseAmount(value) };
  }
  if (field === "date") {
    return { code: "ERR DATE", value: parseDate(value) };
  }
  if (field === "merchant") {
    return { code: "ERR NAME", value: parseName(value) };
  }
  if (field === "category") {
    return { code: "ERR NAME", value: parseCategory(value, false) };
  }
  return { code: "ERR FIELD", value: null };
}

function applyUpd(store, history, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const rid = parseId(args[0]);
  if (rid === null) {
    return "ERR ID";
  }
  const receipt = store.get(rid);
  if (receipt === null) {
    return "ERR NOTFOUND";
  }
  const checked = parseFieldValue(args[1], args[2]);
  if (checked.value === null) {
    return checked.code;
  }
  history.recordUpd(receipt, args[1]);
  receipt[args[1]] = checked.value;
  return "OK UPD " + rid;
}

function applyDel(store, history, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const rid = parseId(args[0]);
  if (rid === null) {
    return "ERR ID";
  }
  const receipt = store.get(rid);
  if (receipt === null) {
    return "ERR NOTFOUND";
  }
  history.recordDel(receipt);
  store.remove(rid);
  return "OK DEL " + rid;
}

module.exports = { applyAdd, applyUpd, applyDel, parseFieldValue };
