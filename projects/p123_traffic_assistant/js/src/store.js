"use strict";

function initState() {
  return { roads: new Map(), history: [] };
}

function makeRoad(roadId, left, right, length, quality) {
  return {
    id: roadId,
    a: left,
    b: right,
    length: length,
    quality: quality,
    flow: 0,
    accident: 0,
  };
}

function cloneRoad(road) {
  if (road === undefined || road === null) {
    return null;
  }
  return { ...road };
}

function getRoad(state, roadId) {
  return state.roads.get(roadId);
}

function storeRoad(state, road) {
  state.roads.set(road.id, road);
}

function removeRoad(state, roadId) {
  state.roads.delete(roadId);
}

function sortedRoads(state) {
  const rows = Array.from(state.roads.values());
  rows.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return rows;
}

function incidentRoads(state, node) {
  const rows = Array.from(state.roads.values()).filter(
    (road) => road.a === node || road.b === node
  );
  rows.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return rows;
}

function nodeExists(state, node) {
  for (const road of state.roads.values()) {
    if (road.a === node || road.b === node) {
      return true;
    }
  }
  return false;
}

function roadCount(state) {
  return state.roads.size;
}

module.exports = {
  initState,
  makeRoad,
  cloneRoad,
  getRoad,
  storeRoad,
  removeRoad,
  sortedRoads,
  incidentRoads,
  nodeExists,
  roadCount,
};
