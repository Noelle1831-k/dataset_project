"use strict";

const MAX_ITEMS = 64;
const MAX_HISTORY = 256;

function createStore() {
  return { items: {}, history: [] };
}

function countOf(store) {
  return Object.keys(store.items).length;
}

function hasItem(store, id) {
  return Object.prototype.hasOwnProperty.call(store.items, id);
}

function getItem(store, id) {
  if (!hasItem(store, id)) {
    return null;
  }
  return store.items[id];
}

function insertItem(store, item) {
  store.items[item.id] = item;
  return item;
}

function removeItem(store, id) {
  if (!hasItem(store, id)) {
    return null;
  }
  const removed = store.items[id];
  delete store.items[id];
  return removed;
}

function pushHistory(store, record) {
  if (store.history.length >= MAX_HISTORY) {
    return false;
  }
  store.history.push(record);
  return true;
}

function popHistory(store) {
  if (store.history.length === 0) {
    return null;
  }
  return store.history.pop();
}

function sortedIds(store) {
  const ids = Object.keys(store.items);
  ids.sort(function ascending(a, b) {
    if (a < b) {
      return -1;
    }
    if (a > b) {
      return 1;
    }
    return 0;
  });
  return ids;
}

function canAdd(store) {
  return countOf(store) < MAX_ITEMS;
}

function cloneItem(item) {
  return { id: item.id, hue: item.hue, sat: item.sat, bri: item.bri, name: item.name };
}

module.exports = {
  MAX_ITEMS, MAX_HISTORY,
  createStore, countOf, hasItem, getItem, insertItem, removeItem,
  pushHistory, popHistory, sortedIds, canAdd, cloneItem
};
