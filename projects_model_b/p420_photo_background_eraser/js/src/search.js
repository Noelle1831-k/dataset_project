"use strict";

const { coverageBp, erasedCount, stateOf } = require("./domain");

function compareIds(left, right) {
  if (left.imageId < right.imageId) {
    return -1;
  }
  if (left.imageId > right.imageId) {
    return 1;
  }
  return 0;
}

function compareCoverage(left, right) {
  const coverage = coverageBp(right) - coverageBp(left);
  if (coverage !== 0) {
    return coverage;
  }
  const erased = erasedCount(right) - erasedCount(left);
  return erased !== 0 ? erased : compareIds(left, right);
}

function compareErased(left, right) {
  const erased = erasedCount(right) - erasedCount(left);
  if (erased !== 0) {
    return erased;
  }
  const coverage = coverageBp(right) - coverageBp(left);
  return coverage !== 0 ? coverage : compareIds(left, right);
}

function rankImages(images, metric) {
  if (metric === "coverage") {
    return images.slice().sort(compareCoverage);
  }
  if (metric === "erased") {
    return images.slice().sort(compareErased);
  }
  return images.slice().sort(compareIds);
}

function evaluateLeaderboard(registry, state, metric, top) {
  const matched = registry.all().filter(
    (image) => state === "all" || stateOf(image) === state
  );
  const rows = rankImages(matched, metric).slice(0, top);
  return { matched: matched.length, rows };
}

module.exports = { rankImages, evaluateLeaderboard };
