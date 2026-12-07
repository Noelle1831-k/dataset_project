"use strict";

const query = require("./query");
const ranking = require("./ranking");

function integerMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function paletteSpread(canvas) {
  const counts = ranking.colorCounts(canvas);
  let distinct = 0;
  for (let value = 0; value < 256; value += 1) {
    if (counts[value] > 0) {
      distinct += 1;
    }
  }
  return distinct;
}

function statsReport(canvas) {
  if (canvas === null || canvas === undefined) {
    return "ERR NO_CANVAS";
  }
  let total = 0;
  for (let i = 0; i < canvas.grid.length; i += 1) {
    total += canvas.grid[i];
  }
  const count = canvas.pixelCount();
  const distinct = paletteSpread(canvas);
  const seams = query.seamMetrics(canvas);
  return "STATS " + canvas.width + " " + canvas.height + " " + total + " " +
    integerMean(total, count) + " " + distinct + " " + seams[0] + " " + seams[1];
}

function regionReport(canvas, region) {
  const stats = query.rangeStat(canvas, region);
  if (stats === null) {
    return "ERR RANGE";
  }
  return "STAT " + stats.min + " " + stats.max + " " + stats.mean + " " +
    stats.sum + " " + stats.count;
}

module.exports = { integerMean, paletteSpread, statsReport, regionReport };
