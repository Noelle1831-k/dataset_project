"use strict";

function addElement(store, history, item) {
  if (store.has(item.id)) {
    return "EXISTS";
  }
  store.put(item);
  history.recordAdd(item.id);
  return null;
}

function updateElement(store, history, item) {
  const old = store.get(item.id);
  if (old === undefined) {
    return "NOT_FOUND";
  }
  history.recordUpdate(old);
  store.put(item);
  return null;
}

function deleteElement(store, history, ident) {
  const old = store.get(ident);
  if (old === undefined) {
    return "NOT_FOUND";
  }
  history.recordDelete(old);
  store.remove(ident);
  return null;
}

function applyUndo(store, history) {
  const entry = history.popEntry();
  if (entry === null) {
    return null;
  }
  if (entry.op === "ADD") {
    store.remove(entry.id);
  } else {
    store.put(entry.item);
  }
  return [entry.op, entry.id];
}

module.exports = { addElement, updateElement, deleteElement, applyUndo };
