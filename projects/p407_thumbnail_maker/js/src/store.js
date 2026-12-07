"use strict";

const parser = require("./parser");

const MAX_ASSETS = 12;
const MAX_LAYERS = 8;
const EMPTY_FORMAT = "none";

function newState() {
  return { assets: [] };
}

function findIndex(state, assetId) {
  for (let index = 0; index < state.assets.length; index += 1) {
    if (state.assets[index].id === assetId) {
      return index;
    }
  }
  return -1;
}

function getAsset(state, assetId) {
  const index = findIndex(state, assetId);
  return index < 0 ? null : state.assets[index];
}

function hasCapacity(state) {
  return state.assets.length < MAX_ASSETS;
}

function buildAsset(assetId, width, height, color) {
  return {
    id: assetId,
    width,
    height,
    bg: [color[0], color[1], color[2]],
    layers: [],
    filters: 0,
    last_format: EMPTY_FORMAT,
    exports: 0,
  };
}

function buildLayer(kind, x, y, w, h, color, label) {
  return {
    kind, x, y, w, h,
    color: [color[0], color[1], color[2]],
    label,
  };
}

function copyAsset(asset) {
  const layers = asset.layers.map((layer) => ({
    kind: layer.kind,
    x: layer.x,
    y: layer.y,
    w: layer.w,
    h: layer.h,
    color: [layer.color[0], layer.color[1], layer.color[2]],
    label: layer.label,
  }));
  return {
    id: asset.id,
    width: asset.width,
    height: asset.height,
    bg: [asset.bg[0], asset.bg[1], asset.bg[2]],
    layers,
    filters: asset.filters,
    last_format: asset.last_format,
    exports: asset.exports,
  };
}

function cloneState(state) {
  return { assets: state.assets.map(copyAsset) };
}

function restoreState(state, snapshot) {
  state.assets = snapshot.assets.map(copyAsset);
}

function removeAssetAt(state, index) {
  state.assets.splice(index, 1);
}

function identIsFree(state, assetId) {
  return parser.validId(assetId) && findIndex(state, assetId) < 0;
}

module.exports = {
  MAX_ASSETS, MAX_LAYERS, EMPTY_FORMAT, newState, findIndex, getAsset,
  hasCapacity, buildAsset, buildLayer, copyAsset, cloneState,
  restoreState, removeAssetAt, identIsFree,
};
