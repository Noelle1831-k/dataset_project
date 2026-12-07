"use strict";

const { ProtocolError } = require("./lexer");

function createRegistry() {
  const items = new Map();

  function snapshot() {
    return new Map(items);
  }

  function restore(state) {
    items.clear();
    for (const [key, value] of state.entries()) {
      items.set(key, value);
    }
  }

  function add(product) {
    if (items.has(product.pid)) {
      throw new ProtocolError("EXISTS", "duplicate product");
    }
    items.set(product.pid, product);
  }

  function put(product) {
    items.set(product.pid, product);
  }

  function remove(pid) {
    if (!items.has(pid)) {
      throw new ProtocolError("NOT_FOUND", "unknown product");
    }
    items.delete(pid);
  }

  function get(pid) {
    const value = items.get(pid);
    return value === undefined ? null : value;
  }

  function all() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function count() {
    return items.size;
  }

  return { snapshot, restore, add, put, remove, get, all, count };
}

module.exports = { createRegistry };
