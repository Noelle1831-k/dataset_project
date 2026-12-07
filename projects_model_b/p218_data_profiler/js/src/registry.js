"use strict";

const { cloneDataset } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(dataset) {
    if (items.has(dataset.ident)) return false;
    items.set(dataset.ident, dataset);
    return true;
  }

  function get(ident) {
    return items.get(ident) || null;
  }

  function remove(ident) {
    if (!items.has(ident)) return false;
    items.delete(ident);
    return true;
  }

  function allSorted() {
    const keys = Array.from(items.keys()).sort();
    return keys.map((key) => items.get(key));
  }

  function size() {
    return items.size;
  }

  function totalSamples() {
    let total = 0;
    for (const dataset of items.values()) total += dataset.values.length;
    return total;
  }

  function missingSamples() {
    let total = 0;
    for (const dataset of items.values()) {
      for (const value of dataset.values) {
        if (value === null) total += 1;
      }
    }
    return total;
  }

  function snapshot() {
    const state = new Map();
    for (const [key, dataset] of items.entries()) state.set(key, cloneDataset(dataset));
    return state;
  }

  function restore(state) {
    items.clear();
    for (const [key, dataset] of state.entries()) items.set(key, cloneDataset(dataset));
  }

  return { add, get, remove, allSorted, size, totalSamples, missingSamples, snapshot, restore };
}

module.exports = { createRegistry };
