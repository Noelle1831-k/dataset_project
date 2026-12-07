"use strict";

const MAX_ITEMS = 200;
const state = { items: [] };

function reset() {
  state.items = [];
}

function size() {
  return state.items.length;
}

function findIndex(itemId) {
  for (let index = 0; index < state.items.length; index += 1) {
    if (state.items[index].id === itemId) {
      return index;
    }
  }
  return -1;
}

function get(itemId) {
  const index = findIndex(itemId);
  if (index < 0) {
    return null;
  }
  return state.items[index];
}

function insert(record) {
  if (state.items.length >= MAX_ITEMS) {
    return false;
  }
  state.items.push(record);
  return true;
}

function removeAt(index) {
  if (index < 0 || index >= state.items.length) {
    return null;
  }
  const record = state.items[index];
  state.items.splice(index, 1);
  return record;
}

function replaceAll(records) {
  state.items = [];
  for (let index = 0; index < records.length; index += 1) {
    state.items.push(records[index]);
  }
}

function cloneItems() {
  return state.items.map((record) => ({ ...record }));
}

function allItems() {
  return state.items;
}

function sortedItems() {
  const ordered = state.items.slice();
  ordered.sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return ordered;
}

module.exports = {
  MAX_ITEMS,
  state,
  reset,
  size,
  findIndex,
  get,
  insert,
  removeAt,
  replaceAll,
  cloneItems,
  allItems,
  sortedItems,
};
