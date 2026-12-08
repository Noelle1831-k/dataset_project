"use strict";

const { ProtocolError } = require("./lexer");
const { cloneTerritory } = require("./domain");

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();

  function clear() {
    items.clear();
  }

  function add(territory) {
    if (items.has(territory.tid)) {
      throw new ProtocolError("DUPLICATE", territory.tid);
    }
    items.set(territory.tid, territory);
  }

  function has(tid) {
    return items.has(tid);
  }

  function require(tid) {
    if (!items.has(tid)) {
      throw new ProtocolError("NOT_FOUND", tid);
    }
    return items.get(tid);
  }

  function allItems() {
    return Array.from(items.values()).sort((left, right) =>
      compareText(left.tid, right.tid));
  }

  function ownerTotals() {
    const totals = new Map();
    for (const territory of items.values()) {
      let row = totals.get(territory.owner);
      if (row === undefined) {
        row = {
          owner: territory.owner, territories: 0, troops: 0, income: 0,
          gold: 0, defense: 0, fort: 0, develop: 0,
        };
        totals.set(territory.owner, row);
      }
      row.territories += 1;
      row.troops += territory.troops;
      row.income += territory.income;
      row.gold += territory.gold;
      row.defense += territory.defense;
      row.fort += territory.fort;
      row.develop += territory.develop;
    }
    return Array.from(totals.values());
  }

  function restore(frameItems) {
    items.clear();
    for (const territory of frameItems) {
      const copy = cloneTerritory(territory);
      items.set(copy.tid, copy);
    }
  }

  function count() {
    return items.size;
  }

  return { clear, add, has, require, allItems, ownerTotals, restore, count };
}

module.exports = { createRegistry, compareText };
