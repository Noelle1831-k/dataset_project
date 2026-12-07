"use strict";

const analytics = require("./analytics");
const history = require("./history");
const parser = require("./parser");
const store = require("./store");

const SEED_MAX = 1000000;

function transformGrid(grid, width, height, preset) {
  const count = grid.length;
  const stage = [];
  for (let index = 0; index < count; index += 1) {
    stage.push(analytics.clampPixel(grid[index] + preset.brightness));
  }
  const factor = 100 + preset.contrast;
  for (let index = 0; index < count; index += 1) {
    const delta = (stage[index] - 128) * factor;
    stage[index] = analytics.clampPixel(128 + analytics.truncDiv(delta, 100));
  }
  const total = analytics.gridSum(stage);
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const saturation = preset.saturation;
  for (let index = 0; index < count; index += 1) {
    const delta = (stage[index] - mean) * saturation;
    stage[index] = analytics.clampPixel(mean + analytics.truncDiv(delta, 100));
  }
  const radius = preset.blur;
  if (radius <= 0) {
    return stage;
  }
  const result = new Array(count).fill(0);
  for (let y = 0; y < height; y += 1) {
    const y0 = Math.max(0, y - radius);
    const y1 = Math.min(height - 1, y + radius);
    for (let x = 0; x < width; x += 1) {
      const x0 = Math.max(0, x - radius);
      const x1 = Math.min(width - 1, x + radius);
      let acc = 0;
      let cnt = 0;
      for (let yy = y0; yy <= y1; yy += 1) {
        const base = yy * width;
        for (let xx = x0; xx <= x1; xx += 1) {
          acc += stage[base + xx];
          cnt += 1;
        }
      }
      result[y * width + x] = Math.floor(acc / cnt);
    }
  }
  return result;
}

function createImage(state, tokens) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const imageId = tokens[1];
  if (!parser.validId(imageId)) {
    return "ERR ARG";
  }
  const width = parser.parseInteger(tokens[2]);
  const height = parser.parseInteger(tokens[3]);
  const seed = parser.parseInteger(tokens[4]);
  if (width === null || height === null || seed === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(width, 1, 64)) {
    return "ERR DOMAIN";
  }
  if (!parser.inRange(height, 1, 64)) {
    return "ERR DOMAIN";
  }
  if (width * height > store.MAX_PIXELS) {
    return "ERR DOMAIN";
  }
  if (!parser.inRange(seed, 0, SEED_MAX)) {
    return "ERR DOMAIN";
  }
  if (store.findImage(state, imageId) !== null) {
    return "ERR EXISTS";
  }
  if (Object.keys(state.images).length >= store.MAX_IMAGES) {
    return "ERR CAPACITY";
  }
  const grid = store.genGrid(width, height, seed);
  store.addImage(state, imageId, width, height, grid);
  history.recordImage(state, imageId);
  return "OK IMAGE " + imageId + " " + width + " " + height + " " +
    analytics.gridChecksum(grid);
}

function defineFilter(state, tokens) {
  if (tokens.length !== 6) {
    return "ERR SYNTAX";
  }
  const filterId = tokens[1];
  if (!parser.validId(filterId)) {
    return "ERR ARG";
  }
  const values = [];
  for (let index = 2; index < 6; index += 1) {
    const number = parser.parseInteger(tokens[index]);
    if (number === null) {
      return "ERR ARG";
    }
    values.push(number);
  }
  const brightness = values[0];
  const contrast = values[1];
  const saturation = values[2];
  const blur = values[3];
  if (!parser.inRange(brightness, -100, 100)) {
    return "ERR DOMAIN";
  }
  if (!parser.inRange(contrast, -100, 100)) {
    return "ERR DOMAIN";
  }
  if (!parser.inRange(saturation, 0, 200)) {
    return "ERR DOMAIN";
  }
  if (!parser.inRange(blur, 0, 5)) {
    return "ERR DOMAIN";
  }
  if (store.findFilter(state, filterId) !== null) {
    return "ERR EXISTS";
  }
  if (Object.keys(state.filters).length >= store.MAX_FILTERS) {
    return "ERR CAPACITY";
  }
  store.addFilter(state, filterId, brightness, contrast, saturation, blur);
  history.recordFilter(state, filterId);
  return "OK FILTER " + filterId + " " + brightness + " " + contrast + " " +
    saturation + " " + blur;
}

function applyFilter(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const imageId = tokens[1];
  const filterId = tokens[2];
  if (!parser.validId(imageId) || !parser.validId(filterId)) {
    return "ERR ARG";
  }
  const image = store.findImage(state, imageId);
  if (image === null) {
    return "ERR NOTFOUND";
  }
  const preset = store.findFilter(state, filterId);
  if (preset === null) {
    return "ERR NOTFOUND";
  }
  const oldGrid = image.grid;
  const newGrid = transformGrid(oldGrid, image.w, image.h, preset);
  history.recordApply(state, imageId, oldGrid);
  image.grid = newGrid;
  state.applies += 1;
  const metrics = analytics.gridMetrics(newGrid);
  return "OK APPLY " + imageId + " " + filterId + " " + metrics.checksum +
    " " + metrics.mean + " " + metrics.min + " " + metrics.max;
}

module.exports = { transformGrid, createImage, defineFilter, applyFilter };
