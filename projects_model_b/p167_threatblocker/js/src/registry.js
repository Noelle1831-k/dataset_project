"use strict";

const domain = require("./domain");

function createRegistry() {
  const rows = new Map();
  const order = [];
  const stats = { registered: 0, updates: 0, autoBlocks: 0 };

  function has(ident) {
    return rows.has(ident);
  }

  function get(ident) {
    return rows.has(ident) ? rows.get(ident) : null;
  }

  function add(entity) {
    rows.set(entity.ident, entity);
    order.push(entity.ident);
    stats.registered += 1;
  }

  function size() {
    return order.length;
  }

  function entities() {
    return order.map((ident) => rows.get(ident));
  }

  function snapshot() {
    return order.map((ident) => domain.snapshotOf(rows.get(ident)));
  }

  function restore(saved) {
    rows.clear();
    order.length = 0;
    for (const row of saved) {
      const entity = domain.fromSnapshot(row);
      rows.set(entity.ident, entity);
      order.push(entity.ident);
    }
  }

  function noteAutoBlock() {
    stats.autoBlocks += 1;
  }

  return { has, get, add, size, entities, snapshot, restore, stats, noteAutoBlock };
}

module.exports = { createRegistry };
