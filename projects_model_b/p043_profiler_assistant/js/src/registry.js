"use strict";

function byId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function contains(id) {
    return items.has(id);
  }

  function register(profile) {
    if (items.has(profile.id)) return false;
    items.set(profile.id, profile);
    return true;
  }

  function forceInsert(profile) {
    items.set(profile.id, profile);
  }

  function forceRemove(id) {
    items.delete(id);
  }

  function get(id) {
    return items.get(id);
  }

  function remove(id) {
    const found = items.get(id);
    if (found === undefined) return undefined;
    items.delete(id);
    return found;
  }

  function replace(profile) {
    items.set(profile.id, profile);
  }

  function allSorted() {
    return Array.from(items.values()).sort(byId);
  }

  function values() {
    return Array.from(items.values());
  }

  return {
    count, contains, register, forceInsert, forceRemove, get, remove,
    replace, allSorted, values,
  };
}

module.exports = { createRegistry, byId };
