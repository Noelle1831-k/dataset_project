"use strict";

const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");

function doCreate(store, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const name = tokens[1];
  if (!parser.isIdent(name)) {
    return "ERR BAD_ARG";
  }
  if (store.find(name) !== null) {
    return "ERR EXISTS";
  }
  if (store.count() >= storeModule.MAX_DATASETS) {
    return "ERR TOO_MANY";
  }
  store.create(name);
  return "OK CREATED " + name;
}

function doAdd(store, tokens, history) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const name = tokens[1];
  if (!parser.isIdent(name) || !parser.isIdent(tokens[2]) ||
      !parser.isIdent(tokens[3])) {
    return "ERR BAD_ARG";
  }
  const value = parser.parseInteger(tokens[4]);
  if (value === null) {
    return "ERR BAD_ARG";
  }
  const dataset = store.find(name);
  if (dataset === null) {
    return "ERR NO_DS";
  }
  if (dataset.size() >= storeModule.MAX_ROWS) {
    return "ERR FULL";
  }
  if (history.size() >= historyModule.MAX_HISTORY) {
    return "ERR FULL";
  }
  const rid = store.allocate(dataset);
  const record = new storeModule.Record(rid, tokens[2], tokens[3], value);
  dataset.records.push(record);
  history.push({
    kind: "add",
    ds: name,
    rid: rid,
    prevNextId: rid,
  });
  return "OK ADDED " + String(rid);
}

function doUpdate(store, tokens, history) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const name = tokens[1];
  if (!parser.isIdent(name)) {
    return "ERR BAD_ARG";
  }
  const dataset = store.find(name);
  if (dataset === null) {
    return "ERR NO_DS";
  }
  const rid = parser.parseUint(tokens[2]);
  if (rid === null || rid === 0) {
    return "ERR BAD_ARG";
  }
  const index = store.rowIndex(dataset, rid);
  if (index < 0) {
    return "ERR NO_ID";
  }
  const field = tokens[3];
  if (field !== "name" && field !== "group" && field !== "value") {
    return "ERR BAD_FIELD";
  }
  let newValue = null;
  if (field === "value") {
    newValue = parser.parseInteger(tokens[4]);
    if (newValue === null) {
      return "ERR BAD_ARG";
    }
  } else {
    if (!parser.isIdent(tokens[4])) {
      return "ERR BAD_ARG";
    }
    newValue = tokens[4];
  }
  const record = dataset.records[index];
  let oldValue;
  if (field === "name") {
    oldValue = record.name;
    record.name = newValue;
  } else if (field === "group") {
    oldValue = record.group;
    record.group = newValue;
  } else {
    oldValue = record.value;
    record.value = newValue;
  }
  history.push({
    kind: "update",
    ds: name,
    rid: rid,
    field: field,
    old: oldValue,
  });
  return "OK UPDATED " + String(rid) + " " + field;
}

function doDelete(store, tokens, history) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const name = tokens[1];
  if (!parser.isIdent(name)) {
    return "ERR BAD_ARG";
  }
  const dataset = store.find(name);
  if (dataset === null) {
    return "ERR NO_DS";
  }
  const rid = parser.parseUint(tokens[2]);
  if (rid === null || rid === 0) {
    return "ERR BAD_ARG";
  }
  const index = store.rowIndex(dataset, rid);
  if (index < 0) {
    return "ERR NO_ID";
  }
  const record = store.removeAt(dataset, index);
  history.push({
    kind: "del",
    ds: name,
    rid: rid,
    pos: index,
    record: record,
  });
  return "OK DELETED " + String(rid);
}

module.exports = { doCreate, doAdd, doUpdate, doDelete };
