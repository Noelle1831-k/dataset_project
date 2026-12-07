"use strict";

const storeLib = require("./store");

const ERR_EMPTY = "ERR EMPTY_HISTORY";
const ERR_CORRUPT = "ERR HISTORY_CORRUPT";
const KNOWN_OPS = ["ADD", "SET", "DEL"];

function verifyRecord(record) {
  if (record === null || typeof record !== "object") {
    return false;
  }
  if (KNOWN_OPS.indexOf(record.op) < 0) {
    return false;
  }
  if (typeof record.id !== "string") {
    return false;
  }
  if (record.op !== "ADD" && !record.prev) {
    return false;
  }
  return true;
}

function applyInverse(store, record) {
  const op = record.op;
  if (op === "ADD") {
    storeLib.removeItem(store, record.id);
    return "ADD";
  }
  storeLib.insertItem(store, storeLib.cloneItem(record.prev));
  if (op === "DEL") {
    return "DEL";
  }
  return "SET";
}

function undo(store) {
  const record = storeLib.popHistory(store);
  if (record === null) {
    return [ERR_EMPTY];
  }
  if (!verifyRecord(record)) {
    return [ERR_CORRUPT];
  }
  const op = applyInverse(store, record);
  return ["OK UNDO " + op];
}

function peekOp(store) {
  if (store.history.length === 0) {
    return null;
  }
  return store.history[store.history.length - 1].op;
}

module.exports = { undo, peekOp, verifyRecord, applyInverse };
