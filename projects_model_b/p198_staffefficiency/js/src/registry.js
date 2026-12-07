"use strict";

const { cloneEmployee } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(employee) {
    if (items.has(employee.ident)) {
      return false;
    }
    items.set(employee.ident, employee);
    return true;
  }

  function get(ident) {
    return items.get(ident) === undefined ? null : items.get(ident);
  }

  function count() {
    return items.size;
  }

  function all() {
    const keys = Array.from(items.keys()).sort();
    return keys.map((key) => items.get(key));
  }

  function snapshot() {
    return all().map((employee) => cloneEmployee(employee));
  }

  function restore(saved) {
    items.clear();
    for (const employee of saved) {
      items.set(employee.ident, cloneEmployee(employee));
    }
  }

  return { add, get, count, all, snapshot, restore };
}

module.exports = { createRegistry };
