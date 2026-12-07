"use strict";

const { DomainError, STATUS_LOW, STATUS_OUT, stockStatus, itemValue } =
  require("./domain");

function createRegistry() {
  const store = new Map();

  function add(item) {
    if (store.has(item.sku)) {
      throw new DomainError("DUP");
    }
    store.set(item.sku, item);
  }

  function find(sku) {
    const item = store.get(sku);
    return item === undefined ? null : item;
  }

  function get(sku) {
    const item = store.get(sku);
    if (item === undefined) {
      throw new DomainError("NOTFOUND");
    }
    return item;
  }

  function put(item) {
    store.set(item.sku, item);
  }

  function remove(sku) {
    store.delete(sku);
  }

  function sortedItems() {
    const keys = Array.from(store.keys()).sort();
    return keys.map((key) => store.get(key));
  }

  function count() {
    return store.size;
  }

  function totalUnits() {
    let total = 0;
    for (const item of store.values()) {
      total += item.stock;
    }
    return total;
  }

  function totalValue() {
    let total = 0;
    for (const item of store.values()) {
      total += itemValue(item);
    }
    return total;
  }

  function lowCount() {
    let total = 0;
    for (const item of store.values()) {
      if (stockStatus(item) === STATUS_LOW) {
        total += 1;
      }
    }
    return total;
  }

  function outCount() {
    let total = 0;
    for (const item of store.values()) {
      if (stockStatus(item) === STATUS_OUT) {
        total += 1;
      }
    }
    return total;
  }

  return {
    add,
    count,
    find,
    get,
    lowCount,
    outCount,
    put,
    remove,
    sortedItems,
    totalUnits,
    totalValue,
  };
}

module.exports = { createRegistry };
