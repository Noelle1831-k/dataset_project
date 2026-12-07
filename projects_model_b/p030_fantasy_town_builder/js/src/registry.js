"use strict";

const { buildingValue } = require("./domain");

function compareId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();
  const cells = new Map();

  function reset(buildings) {
    items.clear();
    cells.clear();
    for (const item of buildings || []) add(item);
  }

  function add(building) {
    items.set(building.id, building);
    cells.set(building.x + ":" + building.y, building.id);
  }

  function remove(id) {
    const item = items.get(id);
    if (item === undefined) return undefined;
    items.delete(id);
    cells.delete(item.x + ":" + item.y);
    return item;
  }

  function find(id) {
    return items.get(id);
  }

  function occupied(x, y) {
    return cells.has(x + ":" + y);
  }

  function count() {
    return items.size;
  }

  function allItems() {
    return Array.from(items.values()).sort(compareId);
  }

  function byType() {
    const counts = {};
    for (const item of items.values()) {
      counts[item.type] = (counts[item.type] || 0) + 1;
    }
    return counts;
  }

  function totalValue() {
    let total = 0;
    for (const item of items.values()) total += buildingValue(item);
    return total;
  }

  return { reset, add, remove, find, occupied, count, items: allItems, byType, totalValue };
}

module.exports = { createRegistry, compareId };
