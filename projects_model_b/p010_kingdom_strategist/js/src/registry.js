"use strict";

const domain = require("./domain");

function createRegistry() {
  let items = new Map();

  function add(kingdom) {
    items.set(kingdom.kid, kingdom);
  }

  function get(kid) {
    return items.get(kid);
  }

  function has(kid) {
    return items.has(kid);
  }

  function all() {
    return Array.from(items.values());
  }

  function snapshot() {
    return all().map((kingdom) => domain.snapshot(kingdom));
  }

  function restore(records) {
    const restored = records.map((record) => domain.restore(record));
    items = new Map(restored.map((kingdom) => [kingdom.kid, kingdom]));
  }

  return {
    add,
    get,
    has,
    all,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
