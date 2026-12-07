"use strict";

const { OWNER_PLAYER, cloneTerritory } = require("./domain");

function createRegistry(seed = []) {
  const byId = new Map();
  const order = [];

  function add(territory) {
    if (!byId.has(territory.tid)) order.push(territory.tid);
    byId.set(territory.tid, territory);
  }

  function get(tid) {
    return byId.get(tid);
  }

  function all() {
    return order.slice().sort().map((tid) => byId.get(tid));
  }

  function owned() {
    return all().filter((territory) => territory.owner === OWNER_PLAYER);
  }

  function ownedCount() {
    return owned().length;
  }

  function totalTroops() {
    return owned().reduce((total, territory) => total + territory.troops, 0);
  }

  function income() {
    return owned().reduce((total, territory) => total + territory.resource * 2, 0);
  }

  function clone() {
    return createRegistry(all().map(cloneTerritory));
  }

  function counters() {
    return { count: order.length, owned: ownedCount() };
  }

  seed.forEach(add);
  return { add, get, all, owned, ownedCount, totalTroops, income, clone, counters };
}

module.exports = { createRegistry };
