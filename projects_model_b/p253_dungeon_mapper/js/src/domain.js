"use strict";

const KIND_ROOM = "room";
const KIND_CORRIDOR = "corridor";
const KIND_TRAP = "trap";
const KIND_TREASURE = "treasure";
const KINDS = [KIND_ROOM, KIND_CORRIDOR, KIND_TRAP, KIND_TREASURE];

const COSTS = {
  room: 8,
  corridor: 4,
  trap: 6,
  treasure: 12,
};

const BONUSES = {
  room: 20,
  corridor: 10,
  trap: 0,
  treasure: 30,
};

function createTile(tileId, kind, x, y, value, risk) {
  // Immutable identity data plus two policy variables.
  return { tileId, kind, x, y, value, risk };
}

function parseKind(text) {
  const kind = String(text).toLowerCase();
  if (!KINDS.includes(kind)) {
    return undefined;
  }
  return kind;
}

function tileCost(tile) {
  return COSTS[tile.kind];
}

function tileScore(tile, links) {
  // Integer-only score, including current undirected link degree.
  const base = Math.floor((tile.value * (100 - tile.risk)) / 100);
  return base + BONUSES[tile.kind] + 4 * links;
}

function tileLabel(tile, links) {
  const score = tileScore(tile, links);
  return `${tile.tileId} kind=${tile.kind} value=${tile.value}` +
    ` risk=${tile.risk} score=${score} links=${links}`;
}

module.exports = {
  KIND_ROOM,
  KIND_CORRIDOR,
  KIND_TRAP,
  KIND_TREASURE,
  KINDS,
  COSTS,
  BONUSES,
  createTile,
  parseKind,
  tileCost,
  tileScore,
  tileLabel,
};
