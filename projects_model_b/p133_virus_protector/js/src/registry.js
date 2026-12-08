"use strict";

function createRegistry() {
  const items = new Map();

  function add(item) {
    items.set(item.id, item);
  }

  function replace(item) {
    items.set(item.id, item);
  }

  function get(ident) {
    return items.get(ident);
  }

  function remove(ident) {
    items.delete(ident);
  }

  function all() {
    return Array.from(items.values()).sort((left, right) => {
      if (left.id < right.id) return -1;
      return left.id > right.id ? 1 : 0;
    });
  }

  function counts() {
    let active = 0;
    for (const item of items.values()) {
      if (!item.quarantined) active += 1;
    }
    const total = items.size;
    return { total, active, quarantined: total - active };
  }

  function risks() {
    return Array.from(items.values(), (item) => item.risk);
  }

  function zones() {
    return new Set(Array.from(items.values(), (item) => item.zone));
  }

  return { add, replace, get, remove, all, counts, risks, zones };
}

module.exports = { createRegistry };
