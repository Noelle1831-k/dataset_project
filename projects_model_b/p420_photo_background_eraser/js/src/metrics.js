"use strict";

const { coverageBp, erasedCount, stateOf } = require("./domain");
const { geometricCount, lastKind } = require("./journal");
const { colorText } = require("./lexer");

function areaValues(image) {
  return image.journal
    .filter((entry) => entry.kind === "ERASE" || entry.kind === "RESTORE")
    .map((entry) => entry.w * entry.h);
}

function evaluateAreaStats(image) {
  const values = areaValues(image).sort((left, right) => left - right);
  if (values.length === 0) {
    return { count: 0, total: 0, mean: 0, median: 0 };
  }
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  const middle = Math.floor(values.length / 2);
  const median = values.length % 2 === 1
    ? values[middle]
    : Math.floor((values[middle - 1] + values[middle]) / 2);
  return {
    count: values.length,
    total,
    mean: Math.floor(total / values.length),
    median,
  };
}

function createLine(image) {
  return `OK CREATE id=${image.imageId} w=${image.width} h=${image.height} area=${image.area}`;
}

function eraseLine(image, added) {
  return `OK ERASE id=${image.imageId} added=${added} erased=${erasedCount(image)} ` +
    `coverage_bp=${coverageBp(image)} rev=${image.journal.length}`;
}

function restoreLine(image, removed) {
  return `OK RESTORE id=${image.imageId} removed=${removed} erased=${erasedCount(image)} ` +
    `coverage_bp=${coverageBp(image)} rev=${image.journal.length}`;
}

function replaceLine(image) {
  return `OK REPLACE id=${image.imageId} bg=${colorText(image.bg)} ` +
    `state=${stateOf(image)} coverage_bp=${coverageBp(image)} rev=${image.journal.length}`;
}

function rollbackLine(image, steps, oldRevision) {
  return `OK ROLLBACK id=${image.imageId} steps=${steps} rev=${oldRevision} ` +
    `now=${image.journal.length} erased=${erasedCount(image)} coverage_bp=${coverageBp(image)}`;
}

function inspectLine(image) {
  const stats = evaluateAreaStats(image);
  const erased = erasedCount(image);
  return `OK INSPECT id=${image.imageId} size=${image.width}x${image.height} ` +
    `bg=${colorText(image.bg)} state=${stateOf(image)} erased=${erased} ` +
    `kept=${image.area - erased} coverage_bp=${coverageBp(image)} ` +
    `rev=${image.journal.length} rect_ops=${geometricCount(image)} ` +
    `area_mean=${stats.mean} area_median=${stats.median} last=${lastKind(image)}`;
}

function leaderboardHeader(matched, shown) {
  return `OK LEADERBOARD matched=${matched} shown=${shown}`;
}

function leaderboardRow(rank, image) {
  return `ROW rank=${rank} id=${image.imageId} state=${stateOf(image)} ` +
    `coverage_bp=${coverageBp(image)} erased=${erasedCount(image)} rev=${image.journal.length}`;
}

module.exports = {
  areaValues,
  evaluateAreaStats,
  createLine,
  eraseLine,
  restoreLine,
  replaceLine,
  rollbackLine,
  inspectLine,
  leaderboardHeader,
  leaderboardRow,
};
