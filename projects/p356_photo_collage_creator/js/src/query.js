"use strict";

const { parseInteger } = require("./parser");
const { effectiveSize, tileArea } = require("./store");

function formatItem(tile) {
  const [outerWidth, outerHeight] = effectiveSize(tile);
  const area = outerWidth * outerHeight;
  return [
    "ITEM", tile.id, tile.x, tile.y, tile.w, tile.h, tile.rot,
    tile.border, outerWidth, outerHeight, area,
  ].join(" ");
}

function showOne(store, tokens) {
  if (!store.hasCanvas()) {
    return "ERR NO_CANVAS";
  }
  if (tokens.length !== 2) {
    return "ERR ARG";
  }
  const rawId = parseInteger(tokens[1]);
  if (rawId === null) {
    return "ERR ARG";
  }
  if (rawId < 1 || rawId > 999999) {
    return "ERR RANGE";
  }
  const tile = store.get(rawId);
  if (tile === undefined) {
    return "ERR NOT_FOUND";
  }
  return formatItem(tile);
}

function showAll(store, tokens) {
  if (!store.hasCanvas()) {
    return "ERR NO_CANVAS";
  }
  if (tokens.length !== 2 && tokens.length !== 3) {
    return "ERR ARG";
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
  const selected = [];
  for (const tile of store.allTiles()) {
    const area = tileArea(tile);
    if (area >= minimum) {
      selected.push({ area, tile });
    }
  }
  const lines = [`LIST ${selected.length}`];
  for (const entry of selected) {
    lines.push(formatItem(entry.tile));
  }
  return lines.join("\n");
}

function show(store, tokens) {
  if (tokens.length < 2) {
    return "ERR ARG";
  }
  if (tokens[1] === "ALL") {
    return showAll(store, tokens);
  }
  return showOne(store, tokens);
}

module.exports = { formatItem, showOne, showAll, show };
