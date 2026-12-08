"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  // Closures expose an indexed repository without leaking the backing Map.
  const items = new Map();

  function count() {
    return items.size;
  }

  function has(ident) {
    return items.has(ident);
  }

  function add(color) {
    if (items.has(color.ident)) {
      throw new DomainError("DUPLICATE");
    }
    items.set(color.ident, color);
  }

  function get(ident) {
    if (!items.has(ident)) {
      throw new DomainError("NOT_FOUND");
    }
    return items.get(ident);
  }

  function update(color) {
    if (!items.has(color.ident)) {
      throw new DomainError("NOT_FOUND");
    }
    items.set(color.ident, color);
  }

  function remove(ident) {
    if (!items.has(ident)) {
      throw new DomainError("NOT_FOUND");
    }
    const color = items.get(ident);
    items.delete(ident);
    return color;
  }

  function values() {
    return Array.from(items.keys())
      .sort((left, right) => (left < right ? -1 : left > right ? 1 : 0))
      .map((ident) => items.get(ident));
  }

  function snapshot() {
    return new Map(items);
  }

  function restore(state) {
    items.clear();
    for (const [ident, color] of state) {
      items.set(ident, color);
    }
  }

  return { count, has, add, get, update, remove, values, snapshot, restore };
}

module.exports = { createRegistry };
