"use strict";

function restoreSource(store, record) {
  const source = store.get(record.id);
  if (source === null) {
    return;
  }
  if (record.kind === "update") {
    source.category = record.category;
    source.target = record.target;
  }
}

function restoreTarget(store, record) {
  const source = store.get(record.id);
  if (source === null) {
    return;
  }
  source.target = record.target;
}

function restoreBook(store, record) {
  const source = store.get(record.id);
  if (source === null) {
    return;
  }
  source.total -= record.amount;
  if (source.total < 0) {
    source.total = 0;
  }
  source.count -= record.count;
  if (source.count < 0) {
    source.count = 0;
  }
}

function restoreUnbook(store, record) {
  const source = store.get(record.id);
  if (source === null) {
    return;
  }
  source.total += record.amount;
  source.count += record.count;
}

function undo(store) {
  const record = store.pop();
  if (record === null) {
    return { error: "ERR STATE", op: null, id: null };
  }
  if (record.kind === "create") {
    store.remove(record.id);
  } else if (record.kind === "update") {
    restoreSource(store, record);
  } else if (record.kind === "target") {
    restoreTarget(store, record);
  } else if (record.kind === "book") {
    restoreBook(store, record);
  } else if (record.kind === "unbook") {
    restoreUnbook(store, record);
  } else {
    return { error: "ERR STATE", op: null, id: null };
  }
  return { error: null, op: record.op, id: record.id };
}

function depth(store) {
  return store.history.length;
}

module.exports = { undo, depth, restoreSource, restoreTarget, restoreBook, restoreUnbook };
