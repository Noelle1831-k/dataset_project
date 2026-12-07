"use strict";

const { parseId, parseScore, validateText, validField } = require("./parser");
const { Record } = require("./store");

function createRow(store, history, args) {
  const id = parseId(args[0]);
  const name = validateText(args[1]);
  const score = parseScore(args[2]);
  const city = validateText(args[3]);
  if (id === null) {
    return "ERR ID";
  }
  if (name === null || city === null) {
    return "ERR VALUE";
  }
  if (score === null) {
    return "ERR SCORE";
  }
  if (store.get(id) !== undefined && store.get(id) !== null) {
    return "ERR EXISTS";
  }
  const record = new Record(id, name, score, city);
  if (!store.insert(record)) {
    return "ERR CAPACITY";
  }
  history.record("create", record.copy());
  return "OK CREATE " + String(id);
}

function updateRow(store, history, args) {
  const id = parseId(args[0]);
  const field = args[1];
  if (id === null) {
    return "ERR ID";
  }
  if (!validField(field)) {
    return "ERR FIELD";
  }
  const current = store.get(id);
  if (current === undefined || current === null) {
    return "ERR NOT_FOUND";
  }
  let value;
  if (field === "score") {
    value = parseScore(args[2]);
    if (value === null) {
      return "ERR SCORE";
    }
  } else {
    value = validateText(args[2]);
    if (value === null) {
      return "ERR VALUE";
    }
  }
  const before = current.copy();
  if (field === "score") {
    current.score = value;
  } else if (field === "name") {
    current.name = value;
  } else {
    current.city = value;
  }
  history.record("update", before);
  return "OK UPDATE " + String(id);
}

function deleteRow(store, history, args) {
  const id = parseId(args[0]);
  if (id === null) {
    return "ERR ID";
  }
  const current = store.get(id);
  if (current === undefined || current === null) {
    return "ERR NOT_FOUND";
  }
  store.remove(id);
  history.record("delete", current.copy());
  return "OK DELETE " + String(id);
}

module.exports = { createRow, updateRow, deleteRow };
