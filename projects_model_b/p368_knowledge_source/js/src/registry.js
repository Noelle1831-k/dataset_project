"use strict";

const { copySource } = require("./domain");

function createRegistry() {
  const data = new Map();
  let version = 0;

  function find(id) {
    return data.get(id) || null;
  }

  function add(source) {
    data.set(source.id, source);
  }

  function replace(source) {
    data.set(source.id, source);
  }

  function remove(id) {
    data.delete(id);
  }

  function all() {
    return Array.from(data.values());
  }

  function count() {
    return data.size;
  }

  function snapshot() {
    return { version, records: all().map(copySource) };
  }

  function restore(state) {
    version = state.version;
    data.clear();
    for (const record of state.records) {
      const copy = copySource(record);
      data.set(copy.id, copy);
    }
  }

  function bump() {
    version += 1;
    return version;
  }

  return { find, add, replace, remove, all, count, snapshot, restore, bump, get version() { return version; } };
}

module.exports = { createRegistry };
