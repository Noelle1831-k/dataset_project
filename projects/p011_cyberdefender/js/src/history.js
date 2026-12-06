"use strict";

function hasHistory(store) {
  return store.history.length > 0;
}

function snapshot(store) {
  const saved = {};
  for (const eid of store.order) {
    saved[eid] = store.events[eid].copy();
  }
  const record = { saved, order: store.order.slice() };
  if (store.history.length >= store.cap) {
    store.history.shift();
  }
  store.history.push(record);
  return store.history.length;
}

function restore(store) {
  if (!hasHistory(store)) {
    return null;
  }
  const record = store.history.pop();
  store.events = record.saved;
  store.order = record.order;
  return store.order.length;
}

module.exports = { hasHistory, snapshot, restore };
