"use strict";

const FIELD_NAMES = ["modules", "loc", "complexity", "team"];

class Item {
  constructor(id, modules, loc, complexity, team) {
    this.id = id;
    this.modules = modules;
    this.loc = loc;
    this.complexity = complexity;
    this.team = team;
  }

  snapshot() {
    return [this.id, this.modules, this.loc, this.complexity, this.team];
  }
}

function initStore() {
  return { items: new Map(), order: 0 };
}

function findItem(store, id) {
  return store.items.get(id);
}

function addItem(store, id, modules, loc, complexity, team) {
  if (store.items.has(id)) {
    return null;
  }
  const item = new Item(id, modules, loc, complexity, team);
  store.items.set(id, item);
  store.order += 1;
  return item;
}

function restoreItem(store, snapshot) {
  const [id, modules, loc, complexity, team] = snapshot;
  if (store.items.has(id)) {
    return null;
  }
  const item = new Item(id, modules, loc, complexity, team);
  store.items.set(id, item);
  store.order += 1;
  return item;
}

function removeItem(store, id) {
  if (!store.items.has(id)) {
    return null;
  }
  const item = store.items.get(id);
  store.items.delete(id);
  return item;
}

function fieldValue(item, index) {
  if (index === 0) {
    return item.modules;
  }
  if (index === 1) {
    return item.loc;
  }
  if (index === 2) {
    return item.complexity;
  }
  if (index === 3) {
    return item.team;
  }
  return -1;
}

function setField(item, index, value) {
  if (index === 0) {
    item.modules = value;
  } else if (index === 1) {
    item.loc = value;
  } else if (index === 2) {
    item.complexity = value;
  } else if (index === 3) {
    item.team = value;
  }
}

function items(store) {
  return Array.from(store.items.values());
}

function countItems(store) {
  return store.items.size;
}

module.exports = {
  FIELD_NAMES,
  Item,
  initStore,
  findItem,
  addItem,
  restoreItem,
  removeItem,
  fieldValue,
  setField,
  items,
  countItems,
};
