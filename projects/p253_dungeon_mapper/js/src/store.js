"use strict";

const { CliError } = require("./parser");

const MAX_TILES = 64;
const MAX_EDGES = 256;
const MAX_HISTORY = 40;
const MAX_DIM = 50;

function newState() {
  return {
    ready: false,
    w: 0,
    h: 0,
    tiles: new Map(),
    edges: [],
    history: [],
  };
}

function ensureReady(state) {
  if (!state.ready) {
    throw new CliError("NOINIT");
  }
}

function initState(state, w, h) {
  state.ready = true;
  state.w = w;
  state.h = h;
  state.tiles = new Map();
  state.edges = [];
  state.history = [];
  return state;
}

function findTile(state, tileId) {
  const tile = state.tiles.get(tileId);
  if (tile === undefined) {
    return null;
  }
  return tile;
}

function positionOwner(state, x, y) {
  for (const [tileId, tile] of state.tiles) {
    if (tile.x === x && tile.y === y) {
      return tileId;
    }
  }
  return null;
}

function snapshotMap(state) {
  const tiles = new Map();
  for (const [tileId, tile] of state.tiles) {
    tiles.set(tileId, { kind: tile.kind, x: tile.x, y: tile.y, value: tile.value });
  }
  const edges = state.edges.map((edge) => [edge[0], edge[1]]);
  return { ready: state.ready, w: state.w, h: state.h, tiles, edges };
}

function restoreMap(state, snap) {
  state.ready = snap.ready;
  state.w = snap.w;
  state.h = snap.h;
  state.tiles = snap.tiles;
  state.edges = snap.edges;
  return state;
}

module.exports = {
  MAX_TILES,
  MAX_EDGES,
  MAX_HISTORY,
  MAX_DIM,
  newState,
  ensureReady,
  initState,
  findTile,
  positionOwner,
  snapshotMap,
  restoreMap,
};
