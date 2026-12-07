"use strict";

const { cloneTarget } = require("./domain");

function createRegistry() {
  const items = Object.create(null);
  let registeredTotal = 0;

  function count() {
    return Object.keys(items).length;
  }

  function get(id) {
    return items[id] || null;
  }

  function has(id) {
    return Object.prototype.hasOwnProperty.call(items, id);
  }

  function put(target) {
    const previous = items[target.id] || null;
    items[target.id] = target;
    return previous;
  }

  function add(target) {
    items[target.id] = target;
    registeredTotal += 1;
  }

  function remove(id) {
    const target = items[id];
    if (!target) return null;
    delete items[id];
    return target;
  }

  function all() {
    return Object.keys(items).map((id) => items[id]);
  }

  function snapshot() {
    const copy = {};
    for (const id of Object.keys(items)) copy[id] = cloneTarget(items[id]);
    return copy;
  }

  return { count, get, has, put, add, remove, all, snapshot, registeredTotal: () => registeredTotal };
}

module.exports = { createRegistry };
