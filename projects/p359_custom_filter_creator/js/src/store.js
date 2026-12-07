"use strict";

const MAX_IMAGES = 64;
const MAX_FILTERS = 64;
const LCG_MOD = 2147483647;
const LCG_MUL = 48271;
const MAX_PIXELS = 1024;

function initState() {
  return {
    images: {},
    filters: {},
    history: [],
    applies: 0,
    undos: 0,
  };
}

function genGrid(width, height, seed) {
  let state = (seed % (LCG_MOD - 1)) + 1;
  const total = width * height;
  const grid = [];
  let step = 0;
  while (step < total) {
    state = (state * LCG_MUL) % LCG_MOD;
    grid.push(state % 256);
    step += 1;
  }
  return grid;
}

function findImage(state, imageId) {
  if (Object.prototype.hasOwnProperty.call(state.images, imageId)) {
    return state.images[imageId];
  }
  return null;
}

function findFilter(state, filterId) {
  if (Object.prototype.hasOwnProperty.call(state.filters, filterId)) {
    return state.filters[filterId];
  }
  return null;
}

function addImage(state, imageId, width, height, grid) {
  state.images[imageId] = { id: imageId, w: width, h: height, grid: grid };
}

function addFilter(state, filterId, brightness, contrast, saturation, blur) {
  state.filters[filterId] = {
    id: filterId,
    brightness: brightness,
    contrast: contrast,
    saturation: saturation,
    blur: blur,
  };
}

function removeImage(state, imageId) {
  if (Object.prototype.hasOwnProperty.call(state.images, imageId)) {
    delete state.images[imageId];
  }
}

function removeFilter(state, filterId) {
  if (Object.prototype.hasOwnProperty.call(state.filters, filterId)) {
    delete state.filters[filterId];
  }
}

module.exports = {
  MAX_IMAGES, MAX_FILTERS, LCG_MOD, LCG_MUL, MAX_PIXELS,
  initState, genGrid, findImage, findFilter,
  addImage, addFilter, removeImage, removeFilter,
};
