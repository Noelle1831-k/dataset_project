"use strict";
const { CANVAS, visibleArea } = require("./domain");
const { FRAMES } = require("./lexer");

function median(values) {
  if (values.length === 0) return 0;
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) return values[middle];
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) return 0;
  return values[Math.max(0, Math.floor((90 * values.length + 99) / 100) - 1)];
}

function buildReport(registry) {
  const photos = registry.ordered();
  const placed = photos.filter((photo) => photo.placed);
  const totalArea = placed.reduce((total, photo) => total + visibleArea(photo), 0);
  const coverage = Math.floor((totalArea * 10000) / (CANVAS * CANVAS));
  const scales = placed.map((photo) => photo.scale_bp).sort((a, b) => a - b);
  const meanScale = scales.length ? Math.floor(scales.reduce((a, b) => a + b, 0) / scales.length) : 0;
  const layers = new Set(placed.map((photo) => photo.layer)).size;
  const outliers = scales.filter((scale) => scale < 5000 || scale > 15000).length;
  let top = null;
  for (const photo of placed) {
    if (!top || visibleArea(photo) > visibleArea(top)
      || (visibleArea(photo) === visibleArea(top) && photo.id < top.id)) top = photo;
  }
  const topLine = top ? `TOP id=${top.id} area=${visibleArea(top)}` : "TOP none";
  const frames = FRAMES.map((frame) => `${frame}=${photos.filter((photo) => photo.frame === frame).length}`).join(" ");
  return [
    `REPORT items=${photos.length} placed=${placed.length} layers=${layers} coverage_bp=${coverage} `
      + `mean_scale=${meanScale} median_scale=${median(scales)} p90_scale=${percentile90(scales)} outliers=${outliers}`,
    topLine,
    `FRAMES ${frames}`,
  ];
}

module.exports = { median, percentile90, buildReport };
