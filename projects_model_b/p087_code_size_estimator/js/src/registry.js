"use strict";

const { CAPACITY } = require("./domain");

function createRegistry() {
  const items = new Map();
  let mutations = 0;

  function count() {
    return items.size;
  }

  function has(id) {
    return items.has(id);
  }

  function get(id) {
    return items.get(id);
  }

  function add(module) {
    if (items.has(module.id) || items.size >= CAPACITY) return false;
    items.set(module.id, module);
    mutations += 1;
    return true;
  }

  function put(module) {
    items.set(module.id, module);
    mutations += 1;
  }

  function remove(id) {
    if (!items.has(id)) return false;
    items.delete(id);
    mutations += 1;
    return true;
  }

  function snapshot(id) {
    return items.get(id);
  }

  function restore(id, before) {
    if (before === undefined || before === null) {
      items.delete(id);
    } else {
      items.set(id, before);
    }
  }

  function list() {
    return Array.from(items.values());
  }

  function total(field) {
    let sum = 0;
    for (const module of items.values()) sum += module[field];
    return sum;
  }

  return {
    count,
    has,
    get,
    add,
    put,
    remove,
    snapshot,
    restore,
    list,
    total,
    mutations: () => mutations,
  };
}

module.exports = { createRegistry };
