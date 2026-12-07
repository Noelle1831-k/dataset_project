"use strict";

const parser = require("./parser");
const store = require("./store");

function compareEntries(a, b) {
  const delta = store.area(b) - store.area(a);
  if (delta !== 0) {
    return delta;
  }
  const layerDelta = a[store.L_FIELD] - b[store.L_FIELD];
  if (layerDelta !== 0) {
    return layerDelta;
  }
  if (a[store.ID_FIELD] < b[store.ID_FIELD]) {
    return -1;
  }
  if (a[store.ID_FIELD] > b[store.ID_FIELD]) {
    return 1;
  }
  return 0;
}

function rankTop(shapes, k) {
  const ordered = shapes.slice().sort(compareEntries);
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  return ordered.slice(0, limit);
}

function formatTop(entries) {
  if (entries.length === 0) {
    return "TOP 0 -";
  }
  const parts = [];
  for (const item of entries) {
    parts.push(item[store.ID_FIELD] + ":" + store.area(item));
  }
  return "TOP " + entries.length + " " + parts.join(",");
}

function applyTop(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const parsed = parser.parseInts(tokens.slice(1), [[1, 4096]]);
  if (parsed.status !== parser.OK_STATUS) {
    return [parser.intError(parsed.status)];
  }
  const entries = rankTop(state.shapes, parsed.values[0]);
  return [formatTop(entries)];
}

function sortedAreas(shapes) {
  const areas = [];
  for (const item of shapes) {
    areas.push(store.area(item));
  }
  areas.sort(function (a, b) {
    return a - b;
  });
  return areas;
}

module.exports = { compareEntries, rankTop, formatTop, applyTop, sortedAreas };
