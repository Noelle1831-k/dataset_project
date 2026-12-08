"use strict";

const { LexFailure } = require("./lexer");

function createRegistry() {
  const items = new Map();
  let creates = 0;
  let updates = 0;
  let removes = 0;

  function size() {
    return items.size;
  }

  function get(ident) {
    if (!items.has(ident)) {
      throw new LexFailure("NOT_FOUND");
    }
    return items.get(ident);
  }

  function add(entity) {
    if (items.has(entity.ident)) {
      throw new LexFailure("EXISTS");
    }
    items.set(entity.ident, entity);
    creates += 1;
  }

  function replace(entity) {
    if (!items.has(entity.ident)) {
      throw new LexFailure("NOT_FOUND");
    }
    items.set(entity.ident, entity);
    updates += 1;
  }

  function remove(ident) {
    if (!items.has(ident)) {
      throw new LexFailure("NOT_FOUND");
    }
    const prior = items.get(ident);
    items.delete(ident);
    removes += 1;
    return prior;
  }

  function restore(entity) {
    items.set(entity.ident, entity);
  }

  function drop(ident) {
    items.delete(ident);
  }

  function values() {
    return Array.from(items.values());
  }

  function opacities() {
    return values().map((entity) => entity.opacity);
  }

  return {
    size,
    get,
    add,
    replace,
    remove,
    restore,
    drop,
    values,
    opacities,
    counters: () => [creates, updates, removes],
  };
}

module.exports = { createRegistry };
