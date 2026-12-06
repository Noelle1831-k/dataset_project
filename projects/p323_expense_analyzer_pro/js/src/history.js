"use strict";

// Bounded undo history and inverse state replay.

const HISTORY_LIMIT = 64;

function push(store, record) {
  store.history.push(record);
  while (store.history.length > HISTORY_LIMIT) {
    store.history.shift();
  }
}

function pop(store) {
  if (store.history.length === 0) {
    return null;
  }
  return store.history.pop();
}

function applyInverse(store, record) {
  const kind = record.kind;
  if (kind === "ADD") {
    store.remove(record.id);
    return;
  }
  if (kind === "UPDATE") {
    store.put(record.id, record.cat, record.amount, record.date);
    return;
  }
  if (kind === "DEL") {
    store.put(record.id, record.cat, record.amount, record.date);
    return;
  }
  if (record.had) {
    store.setBudget(record.cat, record.prev);
  } else {
    store.dropBudget(record.cat);
  }
}

module.exports = { HISTORY_LIMIT, push, pop, applyInverse };
