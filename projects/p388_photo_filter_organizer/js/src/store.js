"use strict";

const MAX_FILTERS = 200;

function newStore() {
  return [];
}

function makeFilter(fid, name, category, tags, strength, favorite) {
  return {
    id: fid,
    name: name,
    category: category,
    tags: tags.slice(),
    strength: strength,
    favorite: favorite,
  };
}

function findIndex(store, fid) {
  for (let idx = 0; idx < store.length; idx += 1) {
    if (store[idx].id === fid) {
      return idx;
    }
  }
  return -1;
}

function findFilter(store, fid) {
  const idx = findIndex(store, fid);
  if (idx < 0) {
    return null;
  }
  return store[idx];
}

function addFilter(store, record) {
  if (store.length >= MAX_FILTERS) {
    return false;
  }
  store.push(record);
  return true;
}

function removeFilter(store, fid) {
  const idx = findIndex(store, fid);
  if (idx < 0) {
    return null;
  }
  return store.splice(idx, 1)[0];
}

function cloneFilters(store) {
  const copy = [];
  for (let idx = 0; idx < store.length; idx += 1) {
    const item = store[idx];
    copy.push({
      id: item.id,
      name: item.name,
      category: item.category,
      tags: item.tags.slice(),
      strength: item.strength,
      favorite: item.favorite,
    });
  }
  return copy;
}

function storeCount(store) {
  return store.length;
}

module.exports = {
  MAX_FILTERS,
  newStore,
  makeFilter,
  findIndex,
  findFilter,
  addFilter,
  removeFilter,
  cloneFilters,
  storeCount,
};
