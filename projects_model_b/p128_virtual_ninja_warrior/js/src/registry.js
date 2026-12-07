'use strict';

const { compareIdentifiers } = require('./domain');

/**
 * Dictionary-backed roster. A Map avoids prototype-key collisions for ids.
 */
function createRegistry() {
  const items = new Map();

  function add(ninja) {
    if (items.has(ninja.ident)) {
      return false;
    }
    items.set(ninja.ident, ninja);
    return true;
  }

  function get(ident) {
    const ninja = items.get(ident);
    return ninja === undefined ? null : ninja;
  }

  function put(ninja) {
    items.set(ninja.ident, ninja);
    return ninja;
  }

  function remove(ident) {
    if (!items.has(ident)) {
      return null;
    }
    const ninja = items.get(ident);
    items.delete(ident);
    return ninja;
  }

  function has(ident) {
    return items.has(ident);
  }

  function all() {
    const snapshot = Array.from(items.values());
    snapshot.sort((left, right) => compareIdentifiers(left.ident, right.ident));
    return snapshot;
  }

  function counts() {
    let active = 0;
    for (const ninja of items.values()) {
      if (ninja.status === 'ACTIVE') {
        active += 1;
      }
    }
    return { active, down: items.size - active };
  }

  function size() {
    return items.size;
  }

  return { add, get, put, remove, has, all, counts, size };
}

module.exports = { createRegistry };
