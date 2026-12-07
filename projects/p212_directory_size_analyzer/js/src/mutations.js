"use strict";

const { Dir } = require("./store");

function applyAdd(store, history, id, name, size, owner, depth) {
  if (store.has(id)) {
    return "ERR DUP_ID";
  }
  if (store.isFull()) {
    return "ERR CAPACITY";
  }
  const record = new Dir(id, name, size, owner, depth);
  store.insert(record);
  history.push({ kind: "ADD", id });
  return `OK ADDED ${id}`;
}

function applyUpdate(store, history, id, size) {
  const record = store.find(id);
  if (record === null) {
    return "ERR NOT_FOUND";
  }
  const previous = record.size;
  record.size = size;
  history.push({ kind: "UPDATE", id, before: previous });
  return `OK UPDATED ${id} ${previous} ${size}`;
}

function applyDelete(store, history, id) {
  const record = store.find(id);
  if (record === null) {
    return "ERR NOT_FOUND";
  }
  const saved = record.clone();
  store.drop(id);
  history.push({ kind: "DEL", id, record: saved });
  return `OK DELETED ${id}`;
}

function applyPurge(store, history, owner) {
  const victims = store.ownerIndex(owner);
  if (victims.length === 0) {
    return "ERR NOT_FOUND";
  }
  for (let i = 0; i < victims.length; i += 1) {
    store.drop(victims[i].id);
  }
  history.push({ kind: "PURGE", owner, records: victims });
  return `OK PURGED ${owner} ${victims.length}`;
}

module.exports = { applyAdd, applyUpdate, applyDelete, applyPurge };
