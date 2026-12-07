"use strict";

const TILE_ORDER = ["RUBY", "TOPAZ", "EMERALD", "AMBER", "ONYX"];
const BASE_POINTS = { RUBY: 9, TOPAZ: 7, EMERALD: 5, AMBER: 3, ONYX: 1 };
const MIN_SIDE = 2;
const MAX_SIDE = 12;
const MAX_PLAYERS = 6;
const MAX_TARGET = 1000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function normalizeTile(raw) {
  const name = raw.toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(BASE_POINTS, name)) {
    throw new DomainError("TILE");
  }
  return name;
}

function basePoints(tile) {
  return BASE_POINTS[tile];
}

function inBounds(row, col, rows, cols) {
  return row >= 0 && row < rows && col >= 0 && col < cols;
}

function createPlayer(pid) {
  return { pid, score: 0, placements: 0, best: 0, tiles: {} };
}

function createPlacement(player, tile, row, col, points) {
  return { player, tile, row, col, points };
}

function adjacencyPoints(tile, adjacent) {
  let same = 0;
  for (const item of adjacent) {
    if (item.tile === tile) {
      same += 1;
    }
  }
  return same * 3 + (adjacent.length - same);
}

function patternPoints(horizontalRun, verticalRun) {
  let bonus = horizontalRun >= 3 ? 8 : 0;
  bonus += verticalRun >= 3 ? 8 : 0;
  return bonus;
}

function placementPoints(tile, adjacent, horizontalRun, verticalRun) {
  return basePoints(tile) + adjacencyPoints(tile, adjacent) +
    patternPoints(horizontalRun, verticalRun);
}

function tileText(tiles) {
  const parts = [];
  for (const tile of TILE_ORDER) {
    const count = tiles[tile] || 0;
    if (count > 0) {
      parts.push(`${tile}:${count}`);
    }
  }
  return parts.length > 0 ? parts.join(",") : "NONE";
}

module.exports = {
  TILE_ORDER,
  BASE_POINTS,
  MIN_SIDE,
  MAX_SIDE,
  MAX_PLAYERS,
  MAX_TARGET,
  DomainError,
  normalizeTile,
  basePoints,
  inBounds,
  createPlayer,
  createPlacement,
  adjacencyPoints,
  patternPoints,
  placementPoints,
  tileText,
};
