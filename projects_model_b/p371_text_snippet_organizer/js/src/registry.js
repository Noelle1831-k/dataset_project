// Indexed snippet repository factory with monotonic sequence allocation.
"use strict";

const { CommandError } = require("./lexer");
const { MAX_RECORDS } = require("./domain");

function createRegistry() {
  const items = new Map();
  let lastSeq = 0;

  function nextSeq() {
    lastSeq += 1;
    return lastSeq;
  }

  function has(id) {
    return items.has(id);
  }

  function get(id) {
    if (!items.has(id)) {
      throw new CommandError("NOT_FOUND");
    }
    return items.get(id);
  }

  function add(item) {
    if (items.has(item.id)) {
      throw new CommandError("EXISTS");
    }
    if (items.size >= MAX_RECORDS) {
      throw new CommandError("FULL");
    }
    items.set(item.id, item);
  }

  function replace(item) {
    if (!items.has(item.id)) {
      throw new CommandError("NOT_FOUND");
    }
    items.set(item.id, item);
  }

  function remove(id) {
    if (!items.has(id)) {
      throw new CommandError("NOT_FOUND");
    }
    const old = items.get(id);
    items.delete(id);
    return old;
  }

  function restore(item) {
    if (items.size >= MAX_RECORDS && !items.has(item.id)) {
      throw new CommandError("FULL");
    }
    items.set(item.id, item);
  }

  function allItems() {
    return Array.from(items.values()).sort((a, b) => a.seq - b.seq);
  }

  function counts() {
    return items.size;
  }

  return { nextSeq, has, get, add, replace, remove, restore, allItems, counts, items };
}

module.exports = { createRegistry };
