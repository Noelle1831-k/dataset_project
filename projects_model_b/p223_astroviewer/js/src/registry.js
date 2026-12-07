"use strict";

const { emptyCounts } = require("./domain");

const CAPACITY = 400;

function createRegistry(capacity = CAPACITY) {
  const items = {};
  const counts = emptyCounts();
  let live = 0;

  function get(oid) {
    const ent = items[oid];
    return ent === undefined ? null : ent;
  }

  function insert(ent) {
    items[ent.oid] = ent;
    counts[ent.kind] += 1;
    live += 1;
    return ent;
  }

  function drop(oid) {
    const ent = items[oid];
    delete items[oid];
    counts[ent.kind] -= 1;
    live -= 1;
    return ent;
  }

  function replace(ent) {
    const old = get(ent.oid);
    if (old !== null && old.kind !== ent.kind) {
      counts[old.kind] -= 1;
      counts[ent.kind] += 1;
    }
    items[ent.oid] = ent;
    return ent;
  }

  function allEntities() {
    return Object.keys(items).sort().map((oid) => items[oid]);
  }

  return {
    get,
    insert,
    drop,
    replace,
    allEntities,
    liveIds: () => Object.keys(items).sort(),
    size: () => live,
    isFull: () => live >= capacity,
    countOf: (kind) => (counts[kind] === undefined ? 0 : counts[kind]),
  };
}

module.exports = { createRegistry, CAPACITY };
