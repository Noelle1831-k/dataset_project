"use strict";

const { cloneElement } = require("./domain");

function createRegistry() {
  const items = new Map();
  let totalWeight = 0;

  function add(element) {
    if (items.has(element.id)) return false;
    items.set(element.id, element);
    totalWeight += element.weight;
    return true;
  }

  function getItem(id) {
    return items.get(id);
  }

  function replace(element) {
    const previous = items.get(element.id);
    if (previous === undefined) return false;
    totalWeight += element.weight - previous.weight;
    items.set(element.id, element);
    return true;
  }

  function remove(id) {
    const previous = items.get(id);
    if (previous === undefined) return false;
    items.delete(id);
    totalWeight -= previous.weight;
    return true;
  }

  function all() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function snapshot() {
    const state = {};
    for (const [key, value] of items.entries()) state[key] = cloneElement(value);
    return state;
  }

  function restore(state) {
    items.clear();
    totalWeight = 0;
    for (const key of Object.keys(state).sort()) {
      const element = cloneElement(state[key]);
      items.set(key, element);
      totalWeight += element.weight;
    }
  }

  return {
    add, getItem, replace, remove, all, snapshot, restore,
    count: () => items.size,
    total: () => totalWeight,
  };
}

function aggregateCounters(registry) {
  return { count: registry.count(), totalWeight: registry.total() };
}

module.exports = { createRegistry, aggregateCounters };
