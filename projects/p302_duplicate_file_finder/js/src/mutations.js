"use strict";

const { parseId, parseRecord } = require("./parser");

function addFile(store, history, args) {
  const record = parseRecord(args);
  if (record === null) {
    return "ERR ARG";
  }
  if (!store.insert(record)) {
    return "ERR CONFLICT";
  }
  history.record("ADD", record);
  return "OK ADD " + record.id;
}

function updateFile(store, history, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const record = parseRecord(args);
  if (record === null) {
    return "ERR ARG";
  }
  const old = store.find(record.id);
  if (old === null) {
    return "ERR NOTFOUND";
  }
  history.record("UPDATE", old);
  store.replace(record);
  return "OK UPDATE " + record.id;
}

function deleteFile(store, history, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const id = parseId(args[0]);
  if (id === null) {
    return "ERR ARG";
  }
  const removed = store.remove(id);
  if (removed === null) {
    return "ERR NOTFOUND";
  }
  history.record("DELETE", removed);
  return "OK DELETE " + id;
}

module.exports = { addFile, updateFile, deleteFile };
