"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function applyTone(channels, name) {
  const [r, g, b] = channels;
  if (name === "grayscale") {
    const lum = Math.floor((299 * r + 587 * g + 114 * b) / 1000);
    return [lum, lum, lum];
  }
  if (name === "warm") {
    return [Math.min(255, r + 20), Math.min(255, g + 8), Math.max(0, b - 16)];
  }
  if (name === "cool") {
    return [Math.max(0, r - 12), Math.min(255, g + 6), Math.min(255, b + 20)];
  }
  if (name === "bright") {
    return [Math.min(255, r + 18), Math.min(255, g + 18), Math.min(255, b + 18)];
  }
  if (name === "contrast") {
    return [r, g, b].map((value) => {
      const delta = value - 128;
      if (delta >= 0) {
        return Math.max(0, Math.min(255, 128 + Math.floor((delta * 115) / 100)));
      }
      return Math.max(0, Math.min(255, 128 - Math.floor(((-delta) * 115) / 100)));
    });
  }
  return [Math.min(255, r + 14), Math.max(0, g - 6), Math.max(0, b - 12)];
}

function cmdCreate(state, tokens) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const assetId = tokens[1];
  if (!parser.validId(assetId)) {
    return "ERR ID";
  }
  const width = parser.parseUint(tokens[2], 1, 256);
  const height = parser.parseUint(tokens[3], 1, 256);
  if (width === null || height === null) {
    return "ERR RANGE";
  }
  const color = parser.parseColor(tokens[4]);
  if (color === null) {
    return "ERR COLOR";
  }
  if (store.findIndex(state, assetId) >= 0) {
    return "ERR DUP";
  }
  if (!store.hasCapacity(state)) {
    return "ERR LIMIT";
  }
  history.recordState(state);
  state.assets.push(store.buildAsset(assetId, width, height, color));
  return `CREATED ${assetId}`;
}

function cmdAdd(state, tokens) {
  if (tokens.length < 8 || tokens.length > 9) {
    return "ERR SYNTAX";
  }
  const asset = store.getAsset(state, tokens[1]);
  if (asset === null) {
    return "ERR NOTFOUND";
  }
  const kind = parser.parseKind(tokens[2]);
  if (kind === null) {
    return "ERR TYPE";
  }
  const coords = [];
  for (const text of tokens.slice(3, 7)) {
    const value = parser.parseUint(text, 0, 256);
    if (value === null) {
      return "ERR RANGE";
    }
    coords.push(value);
  }
  const [x, y, w, h] = coords;
  if (w < 1 || h < 1 || x + w > asset.width || y + h > asset.height) {
    return "ERR BOUNDS";
  }
  const color = parser.parseColor(tokens[7]);
  if (color === null) {
    return "ERR COLOR";
  }
  let label = null;
  if (kind === "text") {
    if (tokens.length !== 9) {
      return "ERR SYNTAX";
    }
    label = parser.parseLabel(tokens[8]);
    if (label === null) {
      return "ERR SYNTAX";
    }
  } else if (tokens.length === 9) {
    return "ERR SYNTAX";
  }
  if (asset.layers.length >= store.MAX_LAYERS) {
    return "ERR LIMIT";
  }
  history.recordState(state);
  const index = asset.layers.length;
  asset.layers.push(store.buildLayer(kind, x, y, w, h, color, label));
  return `ADDED ${asset.id} ${index}`;
}

function cmdFilter(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const asset = store.getAsset(state, tokens[1]);
  if (asset === null) {
    return "ERR NOTFOUND";
  }
  const name = parser.parseFilter(tokens[2]);
  if (name === null) {
    return "ERR TYPE";
  }
  history.recordState(state);
  asset.bg = applyTone(asset.bg, name);
  for (const layer of asset.layers) {
    layer.color = applyTone(layer.color, name);
  }
  asset.filters += 1;
  return `FILTERED ${asset.id} ${name}`;
}

function cmdRemove(state, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return "ERR SYNTAX";
  }
  const asset = store.getAsset(state, tokens[1]);
  if (asset === null) {
    return "ERR NOTFOUND";
  }
  if (tokens.length === 2) {
    history.recordState(state);
    const index = store.findIndex(state, asset.id);
    store.removeAssetAt(state, index);
    return `DROPPED ${asset.id}`;
  }
  const index = parser.parseUint(tokens[2], 0, store.MAX_LAYERS - 1);
  if (index === null) {
    return "ERR RANGE";
  }
  if (index >= asset.layers.length) {
    return "ERR INDEX";
  }
  history.recordState(state);
  asset.layers.splice(index, 1);
  return `REMOVED ${asset.id} ${index}`;
}

module.exports = { applyTone, cmdCreate, cmdAdd, cmdFilter, cmdRemove };
