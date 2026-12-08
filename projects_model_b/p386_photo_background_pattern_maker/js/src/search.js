"use strict";

const { canvasScore } = require("./domain");

function compareCanvases(left, right) {
  const scoreDelta = canvasScore(right) - canvasScore(left);
  if (scoreDelta !== 0) {
    return scoreDelta;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function orderCanvases(canvases) {
  return canvases.slice().sort(compareCanvases);
}

function filterByTone(canvases, low, high) {
  const matches = canvases.filter(
    (canvas) => canvas.tone >= low && canvas.tone <= high
  );
  return orderCanvases(matches);
}

function leaderboard(canvases, limit = 3) {
  const eligible = canvases.filter((canvas) => canvas.pattern !== null);
  return orderCanvases(eligible).slice(0, limit);
}

function matchesStyle(canvas, style) {
  return canvas.pattern !== null && canvas.pattern.style === style;
}

module.exports = {
  compareCanvases,
  orderCanvases,
  filterByTone,
  leaderboard,
  matchesStyle,
};
