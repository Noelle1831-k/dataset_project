"use strict";

const storeModule = require("./store");

function scoreOf(layer) {
  let weight = 100 - Math.abs(layer.bright);
  if (weight < 0) {
    weight = 0;
  }
  const base = layer.pixels * weight;
  return base + layer.contrast * 7;
}

function rankCompare(a, b) {
  const sa = scoreOf(a);
  const sb = scoreOf(b);
  if (sa !== sb) {
    return sb - sa;
  }
  if (a.pixels !== b.pixels) {
    return b.pixels - a.pixels;
  }
  return storeModule.compareId(a.id, b.id);
}

function topK(store, k) {
  if (k <= 0) {
    return [];
  }
  const ranked = store.all();
  ranked.sort(rankCompare);
  const out = [];
  let idx = 0;
  while (idx < ranked.length && idx < k) {
    out.push(ranked[idx]);
    idx += 1;
  }
  return out;
}

function rankRows(layers) {
  const rows = [];
  for (let i = 0; i < layers.length; i += 1) {
    const layer = layers[i];
    rows.push([layer.id, String(scoreOf(layer)), String(layer.pixels)]);
  }
  return rows;
}

function stablePositions(layers) {
  const positions = [];
  let pos = 0;
  let prev = null;
  for (let i = 0; i < layers.length; i += 1) {
    pos += 1;
    const cur = scoreOf(layers[i]);
    const slot = pos;
    positions.push([layers[i].id, slot, cur]);
    prev = cur;
  }
  return { positions: positions, previous: prev };
}

function bestLayer(store) {
  const ranked = topK(store, 1);
  if (ranked.length === 0) {
    return null;
  }
  return ranked[0];
}

module.exports = {
  scoreOf,
  rankCompare,
  topK,
  rankRows,
  stablePositions,
  bestLayer,
};
