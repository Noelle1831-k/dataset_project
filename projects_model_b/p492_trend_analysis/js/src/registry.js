"use strict";

const { MAX_ITEMS } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(entity) {
    if (items.has(entity.id)) return "DUP";
    if (items.size >= MAX_ITEMS) return "FULL";
    items.set(entity.id, entity);
    return null;
  }

  function put(entity) {
    items.set(entity.id, entity);
  }

  function discard(ident) {
    items.delete(ident);
  }

  function remove(ident) {
    const entity = items.get(ident);
    if (entity !== undefined) items.delete(ident);
    return entity;
  }

  function get(ident) {
    return items.get(ident);
  }

  function count() {
    return items.size;
  }

  function values() {
    return Array.from(items.values());
  }

  return { add, put, discard, remove, get, count, values };
}

module.exports = { createRegistry };
