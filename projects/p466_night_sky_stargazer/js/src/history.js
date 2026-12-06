"use strict";

function pending(store) {
  return store.journal.length;
}

function restore(store, action) {
  if (action.kind === "ADD") {
    store.drop(action.star.sid);
    return true;
  }
  if (action.kind === "DEL") {
    store.put(action.star.clone());
    return true;
  }
  if (action.kind === "UPDATE") {
    if (action.previous === null) {
      return false;
    }
    store.put(action.previous.clone());
    return true;
  }
  return false;
}

function undo(store, count) {
  let applied = 0;
  while (applied < count && store.journal.length > 0) {
    const action = store.journal.pop();
    if (!restore(store, action)) {
      continue;
    }
    applied += 1;
  }
  return applied;
}

function rollbackAll(store) {
  let total = 0;
  while (store.journal.length > 0) {
    const action = store.journal.pop();
    if (restore(store, action)) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  pending: pending,
  undo: undo,
  rollbackAll: rollbackAll,
};
