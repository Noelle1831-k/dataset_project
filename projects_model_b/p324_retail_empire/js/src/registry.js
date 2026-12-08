"use strict";

const { MAX_STORES, netProfit, stockUnits } = require("./domain");

function compareIds(a, b) {
  if (a < b) return -1;
  if (a > b) return 1;
  return 0;
}

function createRegistry() {
  const stores = new Map();

  function find(sid) {
    return stores.has(sid) ? stores.get(sid) : null;
  }

  function add(store) {
    if (stores.has(store.sid)) return "EXISTS";
    if (stores.size >= MAX_STORES) return "CAPACITY";
    stores.set(store.sid, store);
    return null;
  }

  function remove(sid) {
    const found = find(sid);
    stores.delete(sid);
    return found;
  }

  function reset() {
    stores.clear();
  }

  function count() {
    return stores.size;
  }

  function ordered() {
    return Array.from(stores.values()).sort((a, b) => compareIds(a.sid, b.sid));
  }

  function totals() {
    let net = 0;
    let revenue = 0;
    let units = 0;
    let stock = 0;
    for (const store of stores.values()) {
      net += netProfit(store);
      revenue += store.revenue;
      units += store.units;
      stock += stockUnits(store);
    }
    return { count: stores.size, net, revenue, units, stock };
  }

  return { find, add, remove, reset, count, ordered, totals };
}

module.exports = { createRegistry, compareIds };
