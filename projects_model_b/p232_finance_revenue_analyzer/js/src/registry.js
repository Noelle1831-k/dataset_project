"use strict";

const { cloneSource } = require("./domain");

function createRegistry() {
  const sources = new Map();

  function add(source) {
    if (sources.has(source.sourceId)) throw new Error("duplicate");
    sources.set(source.sourceId, source);
  }

  function get(sourceId) {
    return sources.get(sourceId);
  }

  function remove(sourceId) {
    const found = sources.get(sourceId);
    sources.delete(sourceId);
    return found;
  }

  function values() {
    return Array.from(sources.values());
  }

  function count() {
    return sources.size;
  }

  function totalRevenue() {
    return values().reduce((total, item) => total + item.revenue, 0);
  }

  function snapshot() {
    const saved = new Map();
    for (const [key, item] of sources.entries()) saved.set(key, cloneSource(item));
    return saved;
  }

  function restore(saved) {
    sources.clear();
    for (const [key, item] of saved.entries()) sources.set(key, cloneSource(item));
  }

  return { add, get, remove, values, count, totalRevenue, snapshot, restore };
}

module.exports = { createRegistry };
