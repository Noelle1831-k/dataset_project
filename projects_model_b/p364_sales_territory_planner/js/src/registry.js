"use strict";

const { LexError } = require("./lexer");

function createRegistry() {
  const items = new Map();
  let totalRegistered = 0;
  let totalRemoved = 0;

  function has(id) {
    return items.has(id);
  }

  function get(id) {
    if (!items.has(id)) throw new LexError("NOTFOUND");
    return items.get(id);
  }

  function add(entity) {
    if (items.has(entity.id)) throw new LexError("DUP");
    items.set(entity.id, entity);
    totalRegistered += 1;
  }

  function replace(entity) {
    if (!items.has(entity.id)) throw new LexError("NOTFOUND");
    items.set(entity.id, entity);
  }

  function remove(id) {
    if (!items.has(id)) throw new LexError("NOTFOUND");
    const entity = items.get(id);
    items.delete(id);
    totalRemoved += 1;
    return entity;
  }

  function entities() {
    return [...items.values()].sort((left, right) => (
      left.id < right.id ? -1 : (left.id > right.id ? 1 : 0)
    ));
  }

  function snapshot() {
    const copy = new Map();
    for (const [key, value] of items.entries()) copy.set(key, { ...value });
    return { items: copy, totalRegistered, totalRemoved };
  }

  function restore(state) {
    items.clear();
    for (const [key, value] of state.items.entries()) items.set(key, { ...value });
    totalRegistered = state.totalRegistered;
    totalRemoved = state.totalRemoved;
  }

  return {
    has, get, add, replace, remove, entities, snapshot, restore,
    count: () => items.size,
    counters: () => ({ totalRegistered, totalRemoved }),
  };
}

module.exports = { createRegistry };
