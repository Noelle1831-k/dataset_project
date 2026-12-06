"use strict";

const storeModule = require("./store");

function newHistory() {
  return [];
}

function recordAction(history, action, id, before) {
  history.push({
    action,
    id,
    before: storeModule.copyEntry(before),
  });
}

function historyDepth(history) {
  return history.length;
}

function undoLast(store, history) {
  if (history.length === 0) {
    return null;
  }
  const record = history.pop();
  const action = record.action;
  const id = record.id;
  if (action === "ADD") {
    storeModule.storeRemove(store, id);
  } else if (action === "UPDATE") {
    if (record.before !== null) {
      store.items.set(id, storeModule.copyEntry(record.before));
    }
  } else if (action === "DELETE") {
    if (record.before !== null && !store.items.has(id)) {
      storeModule.storeInsert(store, record.before);
    }
  }
  store.order += 1;
  return record;
}

function peekAction(history) {
  if (history.length === 0) {
    return null;
  }
  const last = history[history.length - 1];
  return { action: last.action, id: last.id };
}

module.exports = {
  newHistory, recordAction, historyDepth, undoLast, peekAction,
};
