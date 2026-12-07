"use strict";
const domain = require("./domain");

// Dictionary-backed store whose outgoing index is rebuilt after each mutation.
function createRegistry() {
  const roads = new Map();
  let outgoing = new Map();

  function reindex() {
    outgoing = new Map();
    for (const road of roads.values()) {
      if (!outgoing.has(road.from)) outgoing.set(road.from, []);
      outgoing.get(road.from).push(road);
    }
    for (const edges of outgoing.values()) {
      edges.sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
    }
  }

  return {
    find(rid) {
      return roads.get(rid);
    },
    insert(road) {
      if (roads.has(road.id)) return false;
      roads.set(road.id, road);
      reindex();
      return true;
    },
    remove(rid) {
      if (!roads.has(rid)) return null;
      const removed = roads.get(rid);
      roads.delete(rid);
      reindex();
      return removed;
    },
    replace(road) {
      if (!roads.has(road.id)) return false;
      roads.set(road.id, road);
      reindex();
      return true;
    },
    outgoing(node) {
      return outgoing.get(node) || [];
    },
    allRoads() {
      return Array.from(roads.values())
        .sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
    },
    nodeCount() {
      const names = new Set();
      for (const road of roads.values()) {
        names.add(road.from);
        names.add(road.to);
      }
      return names.size;
    },
    size() {
      return roads.size;
    },
    clone(road) {
      return domain.cloneRoad(road);
    },
  };
}

module.exports = { createRegistry };
