"use strict";

// Core symptom record storage: capacity, id lookup and stable removal.

const MAX_ENTRIES = 512;
const MAX_HISTORY = 1024;

function createStore() {
  return { records: [], capacity: MAX_ENTRIES };
}

function makeRecord(id, day, symptom, severity, duration) {
  return { id, day, symptom, severity, duration };
}

function findIndex(store, id) {
  const records = store.records;
  let index = 0;
  while (index < records.length) {
    if (records[index].id === id) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function byId(store, id) {
  const index = findIndex(store, id);
  if (index < 0) {
    return null;
  }
  return store.records[index];
}

function isFull(store) {
  return store.records.length >= store.capacity;
}

function appendRecord(store, item) {
  if (isFull(store)) {
    return false;
  }
  store.records.push(item);
  return true;
}

function removeAt(store, index) {
  store.records.splice(index, 1);
  return store.records;
}

function count(store) {
  return store.records.length;
}

module.exports = {
  MAX_ENTRIES,
  MAX_HISTORY,
  createStore,
  makeRecord,
  findIndex,
  byId,
  isFull,
  appendRecord,
  removeAt,
  count,
};
