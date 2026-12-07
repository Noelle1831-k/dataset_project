"use strict";

const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const store = require("./store");

function queryImage(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const imageId = tokens[1];
  if (!parser.validId(imageId)) {
    return "ERR ARG";
  }
  const image = store.findImage(state, imageId);
  if (image === null) {
    return "ERR NOTFOUND";
  }
  const metrics = analytics.gridMetrics(image.grid);
  return "OK QUERY " + imageId + " " + image.w + " " + image.h + " " +
    metrics.checksum + " " + metrics.mean + " " + metrics.min + " " +
    metrics.max + " " + metrics.median;
}

function histogram(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const imageId = tokens[1];
  if (!parser.validId(imageId)) {
    return "ERR ARG";
  }
  const bins = parser.parseInteger(tokens[2]);
  if (bins === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(bins, 1, 16)) {
    return "ERR DOMAIN";
  }
  const image = store.findImage(state, imageId);
  if (image === null) {
    return "ERR NOTFOUND";
  }
  const counts = new Array(bins).fill(0);
  for (let index = 0; index < image.grid.length; index += 1) {
    const slot = Math.floor((image.grid[index] * bins) / 256);
    counts[slot] += 1;
  }
  const lines = ["HIST " + imageId + " " + bins];
  let index = 0;
  while (index < bins) {
    lines.push(index + " " + counts[index]);
    index += 1;
  }
  return lines.join("\n");
}

function preview(state, tokens) {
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
  const grid = mutations.transformGrid(image.grid, image.w, image.h, preset);
  const metrics = analytics.gridMetrics(grid);
  return "OK PREVIEW " + imageId + " " + filterId + " " + metrics.checksum +
    " " + metrics.mean + " " + metrics.min + " " + metrics.max;
}

module.exports = { queryImage, histogram, preview };
