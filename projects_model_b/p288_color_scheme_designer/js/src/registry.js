"use strict";

const { ROLES } = require("./domain");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function createRegistry() {
  const items = new Map();

  function has(ident) {
    return items.has(ident);
  }

  function get(ident) {
    return items.get(ident);
  }

  function add(color) {
    if (items.has(color.ident)) {
      return false;
    }
    items.set(color.ident, color);
    return true;
  }

  function replace(color) {
    if (!items.has(color.ident)) {
      return false;
    }
    items.set(color.ident, color);
    return true;
  }

  function remove(ident) {
    return items.delete(ident);
  }

  function count() {
    return items.size;
  }

  function values() {
    return Array.from(items.values()).sort((a, b) => compareIds(a.ident, b.ident));
  }

  function roleCounts() {
    const totals = {};
    for (const role of ROLES) {
      totals[role] = 0;
    }
    for (const color of items.values()) {
      totals[color.role] += 1;
    }
    return totals;
  }

  function snapshot() {
    return values();
  }

  function restore(snapshot) {
    items.clear();
    for (const color of snapshot) {
      items.set(color.ident, color);
    }
  }

  return {
    has, get, add, replace, remove, count, values, roleCounts, snapshot, restore,
  };
}

module.exports = { createRegistry, compareIds };
