"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  const items = {};

  function add(st) {
    items[st.id] = st;
  }

  function has(id) {
    return Object.prototype.hasOwnProperty.call(items, id);
  }

  function get(id) {
    if (!has(id)) {
      throw new DomainError("NOT_FOUND", id);
    }
    return items[id];
  }

  function remove(id) {
    if (!has(id)) {
      throw new DomainError("NOT_FOUND", id);
    }
    delete items[id];
  }

  function ids() {
    return Object.keys(items).sort();
  }

  function all() {
    const ordered = [];
    for (const id of ids()) {
      ordered.push(items[id]);
    }
    return ordered;
  }

  function count() {
    return Object.keys(items).length;
  }

  function levels(type) {
    let total = 0;
    for (const id of Object.keys(items)) {
      if (items[id].type === type) {
        total += items[id].level;
      }
    }
    return total;
  }

  function typeCount(type) {
    let total = 0;
    for (const id of Object.keys(items)) {
      if (items[id].type === type) {
        total += 1;
      }
    }
    return total;
  }

  function replace(list) {
    for (const id of Object.keys(items)) {
      delete items[id];
    }
    for (const st of list) {
      items[st.id] = st;
    }
  }

  return { add, has, get, remove, ids, all, count, levels, typeCount, replace };
}

module.exports = { createRegistry };
