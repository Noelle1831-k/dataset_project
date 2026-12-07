"use strict";

const store = require("./store");

function filterTiles(state, kind) {
  store.ensureReady(state);
  const result = [];
  for (const [tileId, tile] of state.tiles) {
    if (kind === 0 || tile.kind === kind) {
      result.push([tileId, tile]);
    }
  }
  result.sort((left, right) => (left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0));
  return result;
}

function componentStats(state) {
  store.ensureReady(state);
  const identifiers = Array.from(state.tiles.keys());
  if (identifiers.length === 0) {
    return [0, 0];
  }
  const adjacency = new Map();
  for (const tileId of identifiers) {
    adjacency.set(tileId, []);
  }
  for (const edge of state.edges) {
    adjacency.get(edge[0]).push(edge[1]);
    adjacency.get(edge[1]).push(edge[0]);
  }
  const seen = new Set();
  let components = 0;
  let largest = 0;
  for (const start of identifiers) {
    if (seen.has(start)) {
      continue;
    }
    components += 1;
    let size = 0;
    const stack = [start];
    seen.add(start);
    while (stack.length > 0) {
      const current = stack.pop();
      size += 1;
      for (const neighbour of adjacency.get(current)) {
        if (!seen.has(neighbour)) {
          seen.add(neighbour);
          stack.push(neighbour);
        }
      }
    }
    if (size > largest) {
      largest = size;
    }
  }
  return [components, largest];
}

module.exports = { filterTiles, componentStats };
