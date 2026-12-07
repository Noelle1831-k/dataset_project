"use strict";

const { createAsset } = require("./domain");

function createRegistry() {
  const items = new Map();
  let registrations = 0;

  function create(ident, width, height, base, intensity) {
    if (items.has(ident)) {
      return null;
    }
    const asset = createAsset(ident, width, height, base, intensity);
    items.set(ident, asset);
    registrations += 1;
    return asset;
  }

  function find(ident) {
    return items.get(ident) || null;
  }

  function ids() {
    return Array.from(items.keys());
  }

  function list() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function sampleTotal() {
    let total = 0;
    for (const asset of items.values()) {
      total += asset.samples.length;
    }
    return total;
  }

  return { create, find, ids, list, count, sampleTotal };
}

module.exports = { createRegistry };
