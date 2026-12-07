"use strict";

const { readPositions } = require("./parser");
const { effectiveSize } = require("./store");

function reset(store, history, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARG";
  }
  const values = readPositions(tokens, 1, 3);
  if (values === null) {
    return "ERR ARG";
  }
  const width = values[1];
  const height = values[2];
  const background = values[3];
  if (width < 1 || width > 100000) {
    return "ERR RANGE";
  }
  if (height < 1 || height > 100000) {
    return "ERR RANGE";
  }
  if (background < 0 || background > 16777215) {
    return "ERR RANGE";
  }
  history.clear();
  store.reset(width, height, background);
  return `OK RESET ${width} ${height} ${background}`;
}

function place(store, history, tokens) {
  if (!store.hasCanvas()) {
    return "ERR NO_CANVAS";
  }
  if (tokens.length !== 8) {
    return "ERR ARG";
  }
  const values = readPositions(tokens, 1, 7);
  if (values === null) {
    return "ERR ARG";
  }
  const tileId = values[1];
  const x = values[2];
  const y = values[3];
  const width = values[4];
  const height = values[5];
  const rotation = values[6];
  const border = values[7];
  if (tileId < 1 || tileId > 999999) {
    return "ERR RANGE";
  }
  if (x < 0 || x > 100000 || y < 0 || y > 100000) {
    return "ERR RANGE";
  }
  if (width < 1 || width > 20000 || height < 1 || height > 20000) {
    return "ERR RANGE";
  }
  if (rotation < 0 || rotation > 359 || rotation % 90 !== 0) {
    return "ERR RANGE";
  }
  if (border < 0 || border > 64) {
    return "ERR RANGE";
  }
  const tile = { id: tileId, x, y, w: width, h: height, rot: rotation, border };
  const [outerWidth, outerHeight] = effectiveSize(tile);
  if (x + outerWidth > store.width || y + outerHeight > store.height) {
    return "ERR BOUNDS";
  }
  const previous = store.get(tileId);
  if (previous === undefined) {
    if (store.count() >= 256) {
      return "ERR CAPACITY";
    }
    history.recordPlaceNew(tileId);
    store.insert(tile);
    return `OK PLACE ${tileId} NEW`;
  }
  history.recordPlaceUpdate(tileId, previous);
  store.replace(tile);
  return `OK PLACE ${tileId} UPDATE`;
}

function remove(store, history, tokens) {
  if (!store.hasCanvas()) {
    return "ERR NO_CANVAS";
  }
  if (tokens.length !== 2) {
    return "ERR ARG";
  }
  const rawId = require("./parser").parseInteger(tokens[1]);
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
  history.recordRemove(rawId, tile);
  store.erase(rawId);
  return `OK REMOVE ${rawId}`;
}

module.exports = { reset, place, remove };
