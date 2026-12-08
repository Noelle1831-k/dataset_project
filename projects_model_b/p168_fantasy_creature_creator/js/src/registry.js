"use strict";

const { cloneCreature } = require("./domain");

const CAPACITY = 256;

function createRegistry(capacity = CAPACITY) {
  const items = new Map();
  const order = [];

  function size() {
    return order.length;
  }

  function has(cid) {
    return items.has(cid);
  }

  function get(cid) {
    return items.has(cid) ? items.get(cid) : undefined;
  }

  function isFull() {
    return order.length >= capacity;
  }

  function add(creature) {
    items.set(creature.cid, creature);
    order.push(creature.cid);
  }

  function remove(cid) {
    items.delete(cid);
    const index = order.indexOf(cid);
    if (index >= 0) {
      order.splice(index, 1);
    }
  }

  function all() {
    const rows = [];
    for (let index = 0; index < order.length; index += 1) {
      rows.push(items.get(order[index]));
    }
    return rows;
  }

  function snapshot() {
    const records = new Map();
    for (const cid of order) {
      records.set(cid, cloneCreature(items.get(cid)));
    }
    return { ids: order.slice(), records };
  }

  function restore(state) {
    items.clear();
    order.length = 0;
    for (const cid of state.ids) {
      order.push(cid);
      items.set(cid, cloneCreature(state.records.get(cid)));
    }
  }

  function speciesCounts() {
    const counts = {};
    for (const creature of all()) {
      counts[creature.species] = (counts[creature.species] || 0) + 1;
    }
    return Object.keys(counts).sort().map((name) => [name, counts[name]]);
  }

  return { size, has, get, isFull, add, remove, all, snapshot, restore, speciesCounts };
}

module.exports = { CAPACITY, createRegistry };
