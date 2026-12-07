"use strict";

const { createDataset } = require("./domain");

function createRegistry() {
  const records = new Map();

  function register(dataset) {
    if (records.has(dataset.name)) {
      return false;
    }
    records.set(dataset.name, dataset);
    return true;
  }

  function update(dataset) {
    if (!records.has(dataset.name)) {
      return false;
    }
    records.set(dataset.name, dataset);
    return true;
  }

  function remove(name) {
    if (!records.has(name)) {
      return false;
    }
    records.delete(name);
    return true;
  }

  function get(name) {
    return records.get(name);
  }

  function contains(name) {
    return records.has(name);
  }

  function count() {
    return records.size;
  }

  function ids() {
    return Array.from(records.keys()).sort();
  }

  function exportState() {
    const state = {};
    for (const [name, dataset] of records.entries()) {
      state[name] = dataset.tokens.slice();
    }
    return state;
  }

  function restoreState(state) {
    records.clear();
    for (const name of Object.keys(state)) {
      records.set(name, createDataset(name, state[name]));
    }
  }

  return { register, update, remove, get, contains, count, ids, exportState, restoreState };
}

module.exports = { createRegistry };
