"use strict";
const domain = require("./domain");

function createRegistry() {
  const roads = new Map();

  function add(road) {
    if (roads.has(road.roadId)) throw new Error("EXISTS");
    roads.set(road.roadId, road);
  }

  function get(roadId) {
    const road = roads.get(roadId);
    if (road === undefined) throw new Error("NOT_FOUND");
    return road;
  }

  function remove(roadId) {
    if (!roads.has(roadId)) throw new Error("NOT_FOUND");
    roads.delete(roadId);
  }

  function ordered() {
    return Array.from(roads.keys()).sort().map((key) => roads.get(key));
  }

  function snapshot() {
    const state = new Map();
    for (const [key, road] of roads) state.set(key, domain.cloneRoad(road));
    return state;
  }

  function restore(state) {
    roads.clear();
    for (const [key, road] of state) roads.set(key, domain.cloneRoad(road));
  }

  function counts() {
    let closed = 0;
    for (const road of roads.values()) if (road.closed) closed += 1;
    return { total: roads.size, open: roads.size - closed, closed };
  }

  return { add, get, remove, ordered, snapshot, restore, counts };
}

module.exports = { createRegistry };
