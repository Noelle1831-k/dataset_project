"use strict";

const { CliError } = require("./parser");
const query = require("./query");
const store = require("./store");

function tilePoints(tile) {
  const value = tile.value;
  const kind = tile.kind;
  if (kind === 1) {
    return 8 + value;
  }
  if (kind === 2) {
    return 5 + Math.floor(value / 2);
  }
  if (kind === 3) {
    return -(6 + value);
  }
  if (kind === 4) {
    return 12 + value * 2;
  }
  return 0;
}

function rankTiles(state, k, kind) {
  store.ensureReady(state);
  if (k < 1 || k > store.MAX_TILES) {
    throw new CliError("LIMIT");
  }
  const scored = [];
  for (const [tileId, tile] of query.filterTiles(state, kind)) {
    scored.push([tileId, tilePoints(tile)]);
  }
  scored.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0;
  });
  if (scored.length > k) {
    return scored.slice(0, k);
  }
  return scored;
}

function formatTop(state, k, kind) {
  const scored = rankTiles(state, k, kind);
  const pieces = [];
  for (const [tileId, points] of scored) {
    pieces.push(tileId + ":" + String(points));
  }
  if (pieces.length === 0) {
    return "TOP 0";
  }
  return "TOP " + String(pieces.length) + " " + pieces.join(" ");
}

module.exports = { tilePoints, rankTiles, formatTop };
