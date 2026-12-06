"use strict";

function addEntry(store, history, kind, category, amount, note) {
  history.push(store.snapshot());
  const entry = store.insert(kind, category, amount, note);
  return "OK " + entry.eid;
}

function updateAmount(store, history, eid, amount) {
  const entry = store.find(eid);
  if (!entry) {
    return "ERR NOTFOUND " + eid;
  }
  history.push(store.snapshot());
  entry.amount = amount;
  return "OK " + entry.eid;
}

function deleteEntry(store, history, eid) {
  const index = store.findIndex(eid);
  if (index < 0) {
    return "ERR NOTFOUND " + eid;
  }
  history.push(store.snapshot());
  const removed = store.removeAt(index);
  return "OK " + removed.eid;
}

function setLimit(store, history, limit) {
  history.push(store.snapshot());
  store.limit = limit;
  return "OK " + store.limit;
}

function undo(store, history) {
  const snap = history.pop();
  if (!snap) {
    return "ERR STATE";
  }
  store.restore(snap);
  return "OK undo " + store.count();
}

module.exports = { addEntry, updateAmount, deleteEntry, setLimit, undo };
