"use strict";

const { CliError } = require("./parser");
const history = require("./history");
const store = require("./store");

function addTile(state, tileId, kind, x, y, value) {
  store.ensureReady(state);
  if (store.findTile(state, tileId) !== null) {
    throw new CliError("EXISTS");
  }
  if (state.tiles.size >= store.MAX_TILES) {
    throw new CliError("CAPACITY");
  }
  if (x < 0 || x >= state.w || y < 0 || y >= state.h) {
    throw new CliError("RANGE");
  }
  if (value < 0 || value > 999) {
    throw new CliError("RANGE");
  }
  const owner = store.positionOwner(state, x, y);
  if (owner !== null) {
    throw new CliError("POS");
  }
  history.record(state);
  state.tiles.set(tileId, { kind, x, y, value });
  return tileId;
}

function editTile(state, tileId, x, y, value) {
  store.ensureReady(state);
  const tile = store.findTile(state, tileId);
  if (tile === null) {
    throw new CliError("MISSING");
  }
  if (x < 0 || x >= state.w || y < 0 || y >= state.h) {
    throw new CliError("RANGE");
  }
  if (value < 0 || value > 999) {
    throw new CliError("RANGE");
  }
  const owner = store.positionOwner(state, x, y);
  if (owner !== null && owner !== tileId) {
    throw new CliError("POS");
  }
  history.record(state);
  tile.x = x;
  tile.y = y;
  tile.value = value;
  return tileId;
}

function deleteTile(state, tileId) {
  store.ensureReady(state);
  const tile = store.findTile(state, tileId);
  if (tile === null) {
    throw new CliError("MISSING");
  }
  history.record(state);
  state.tiles.delete(tileId);
  const kept = [];
  for (const edge of state.edges) {
    if (edge[0] !== tileId && edge[1] !== tileId) {
      kept.push(edge);
    }
  }
  state.edges = kept;
  return tileId;
}

function linkTiles(state, first, second) {
  store.ensureReady(state);
  if (store.findTile(state, first) === null) {
    throw new CliError("MISSING");
  }
  if (store.findTile(state, second) === null) {
    throw new CliError("MISSING");
  }
  if (first === second) {
    throw new CliError("DUP");
  }
  if (state.edges.length >= store.MAX_EDGES) {
    throw new CliError("CAPACITY");
  }
  for (const edge of state.edges) {
    const same = edge[0] === first && edge[1] === second;
    const swapped = edge[0] === second && edge[1] === first;
    if (same || swapped) {
      throw new CliError("DUP");
    }
  }
  history.record(state);
  state.edges.push([first, second]);
  return [first, second];
}

module.exports = { addTile, editTile, deleteTile, linkTiles };
