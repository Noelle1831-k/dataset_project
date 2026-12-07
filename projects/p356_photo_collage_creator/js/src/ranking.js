"use strict";

const { parseInteger } = require("./parser");
const { effectiveSize, tileArea } = require("./store");

function rankedRows(store, minimum) {
  const candidates = [];
  for (const tile of store.allTiles()) {
    const area = tileArea(tile);
    if (area < minimum) {
      continue;
    }
    const [outerWidth, outerHeight] = effectiveSize(tile);
    candidates.push({ area, id: tile.id, outerWidth, outerHeight });
  }
  candidates.sort((first, second) => {
    if (first.area !== second.area) {
      return second.area - first.area;
    }
    return first.id - second.id;
  });
  return candidates;
}

function top(store, tokens) {
  if (!store.hasCanvas()) {
    return "ERR NO_CANVAS";
  }
  if (tokens.length !== 2 && tokens.length !== 3) {
    return "ERR ARG";
  }
  const limit = parseInteger(tokens[1]);
  if (limit === null) {
    return "ERR ARG";
  }
  if (limit < 0 || limit > 256) {
    return "ERR RANGE";
  }
  let minimum = 0;
  if (tokens.length === 3) {
    minimum = parseInteger(tokens[2]);
    if (minimum === null) {
      return "ERR ARG";
    }
    if (minimum < 0 || minimum > 1000000000) {
      return "ERR RANGE";
    }
  }
  const rows = rankedRows(store, minimum);
  const visible = rows.slice(0, limit);
  const lines = [`TOP ${visible.length}`];
  let position = 1;
  for (const row of visible) {
    lines.push(`RANK ${position} ${row.id} ${row.area} ${row.outerWidth} ${row.outerHeight}`);
    position += 1;
  }
  return lines.join("\n");
}

module.exports = { rankedRows, top };
