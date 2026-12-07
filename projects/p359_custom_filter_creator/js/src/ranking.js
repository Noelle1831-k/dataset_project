"use strict";

const analytics = require("./analytics");
const parser = require("./parser");
const store = require("./store");

const METRICS = ["mean", "range", "checksum", "median"];

function metricValue(image, metric) {
  const metrics = analytics.gridMetrics(image.grid);
  if (metric === "range") {
    return metrics.max - metrics.min;
  }
  if (metric === "checksum") {
    return metrics.checksum;
  }
  if (metric === "median") {
    return metrics.median;
  }
  return metrics.mean;
}

function rankImages(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const metric = tokens[1];
  if (METRICS.indexOf(metric) < 0) {
    return "ERR ARG";
  }
  const limit = parser.parseInteger(tokens[2]);
  if (limit === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(limit, 1, 1000)) {
    return "ERR DOMAIN";
  }
  const rows = [];
  const keys = Object.keys(state.images);
  for (let index = 0; index < keys.length; index += 1) {
    const imageId = keys[index];
    const image = store.findImage(state, imageId);
    rows.push({ id: imageId, value: metricValue(image, metric) });
  }
  rows.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const shown = Math.min(limit, rows.length);
  const lines = ["RANK " + metric + " " + shown];
  let index = 0;
  while (index < shown) {
    lines.push((index + 1) + " " + rows[index].id + " " + rows[index].value);
    index += 1;
  }
  return lines.join("\n");
}

module.exports = { metricValue, rankImages };
