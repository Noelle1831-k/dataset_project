"use strict";

const MAX_POINTS = 256;

function newStore() {
  return { items: new Map(), ids: [] };
}

function pointCount(store) {
  return store.ids.length;
}

function getPoint(store, pid) {
  return store.items.get(pid);
}

function hasPoint(store, pid) {
  return store.items.has(pid);
}

function insertPoint(store, pid, metric, value) {
  if (pointCount(store) >= MAX_POINTS) {
    return false;
  }
  if (store.items.has(pid)) {
    return false;
  }
  const record = { id: pid, metric: metric, value: value };
  store.items.set(pid, record);
  store.ids.push(pid);
  return true;
}

function removePoint(store, pid) {
  const record = store.items.get(pid);
  if (record === undefined) {
    return null;
  }
  store.items.delete(pid);
  const at = store.ids.indexOf(pid);
  if (at >= 0) {
    store.ids.splice(at, 1);
  }
  return record;
}

function overwriteValue(store, pid, value) {
  const item = store.items.get(pid);
  if (item === undefined) {
    return null;
  }
  const oldValue = item.value;
  item.value = value;
  return oldValue;
}

function collectMetric(store, metric) {
  const picked = [];
  for (let i = 0; i < store.ids.length; i += 1) {
    const item = store.items.get(store.ids[i]);
    if (metric === "*" || item.metric === metric) {
      picked.push(item);
    }
  }
  return picked;
}

module.exports = {
  MAX_POINTS,
  newStore,
  pointCount,
  getPoint,
  hasPoint,
  insertPoint,
  removePoint,
  overwriteValue,
  collectMetric,
};
