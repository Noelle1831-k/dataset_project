"use strict";
// Indexed repository of territories with aggregate counters and snapshots.
const domain = require("./domain");

function createRegistry() {
  let items = new Map();

  function reset(regions) {
    items = new Map();
    for (const territory of domain.makeWorld(regions)) {
      items.set(territory.tid, territory);
    }
  }

  function get(tid) {
    return items.get(tid) || null;
  }

  function all() {
    return Array.from(items.keys()).sort((a, b) => a - b).map((tid) => items.get(tid));
  }

  function owned() {
    return all().filter((territory) => territory.owner === 1);
  }

  function count() {
    return items.size;
  }

  function ownedCount() {
    let total = 0;
    for (const territory of items.values()) {
      if (territory.owner === 1) total += 1;
    }
    return total;
  }

  function totalValue(owner = null) {
    let total = 0;
    for (const territory of items.values()) {
      if (owner === null || territory.owner === owner) total += territory.value;
    }
    return total;
  }

  function totalPower(owner = null) {
    let total = 0;
    for (const territory of items.values()) {
      if (owner === null || territory.owner === owner) total += domain.territoryPower(territory);
    }
    return total;
  }

  function snapshot() {
    return all().map((territory) => domain.cloneTerritory(territory));
  }

  function restore(frame) {
    items = new Map();
    for (const territory of frame) {
      items.set(territory.tid, domain.cloneTerritory(territory));
    }
    return items.size;
  }

  return { reset, get, all, owned, count, ownedCount, totalValue, totalPower, snapshot, restore };
}

module.exports = { createRegistry };
