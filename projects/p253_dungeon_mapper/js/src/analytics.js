"use strict";

const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const KIND_KEYS = ["rooms", "corridors", "traps", "treasures"];

function scoreState(state) {
  store.ensureReady(state);
  const tiles = query.filterTiles(state, 0);
  let tileTotal = 0;
  for (const [unusedId, tile] of tiles) {
    tileTotal += ranking.tilePoints(tile);
  }
  const links = state.edges.length;
  const [components, largest] = query.componentStats(state);
  const total = tileTotal + 3 * links + 5 * largest;
  return { total, tiles: tiles.length, links, components, largest };
}

function scoreReport(state) {
  const score = scoreState(state);
  return "SCORE " + String(score.total) + " tiles=" + String(score.tiles) +
    " links=" + String(score.links) + " components=" + String(score.components) +
    " largest=" + String(score.largest);
}

function statsState(state) {
  store.ensureReady(state);
  const tiles = query.filterTiles(state, 0);
  const counts = [0, 0, 0, 0];
  let valueTotal = 0;
  let valueMax = 0;
  for (const [unusedId, tile] of tiles) {
    counts[tile.kind - 1] += 1;
    valueTotal += tile.value;
    if (tile.value > valueMax) {
      valueMax = tile.value;
    }
  }
  const count = tiles.length;
  const mean = count > 0 ? Math.floor(valueTotal / count) : 0;
  const [components, largest] = query.componentStats(state);
  return {
    count,
    value: valueTotal,
    mean,
    max: valueMax,
    counts,
    links: state.edges.length,
    components,
    largest,
  };
}

function statsReport(state) {
  const stats = statsState(state);
  const counts = stats.counts;
  return "STATS tiles=" + String(stats.count) + " value=" + String(stats.value) +
    " mean=" + String(stats.mean) + " max=" + String(stats.max) +
    " rooms=" + String(counts[0]) + " corridors=" + String(counts[1]) +
    " traps=" + String(counts[2]) + " treasures=" + String(counts[3]) +
    " links=" + String(stats.links) + " components=" + String(stats.components) +
    " largest=" + String(stats.largest);
}

module.exports = { KIND_KEYS, scoreState, scoreReport, statsState, statsReport };
