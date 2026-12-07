"use strict";

// Exact integer statistical rollups and canonical report formatting.
const { photoArea } = require("./domain");

function meanFloor(total, count) {
  return count > 0 ? Math.floor(total / count) : 0;
}

function medianFloor(values) {
  if (values.length === 0) {
    return 0;
  }
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function nearestRank90(values) {
  if (values.length === 0) {
    return 0;
  }
  const rank = Math.floor((9 * values.length + 9) / 10);
  return values[Math.max(0, rank - 1)];
}

function countOutliers(values) {
  const count = values.length;
  const total = values.reduce((sum, value) => sum + value, 0);
  return values.filter((value) => value * count > 2 * total).length;
}

function computeMetrics(template, photos) {
  const values = photos.map((photo) => photoArea(photo)).sort((a, b) => a - b);
  const count = values.length;
  const total = values.reduce((sum, value) => sum + value, 0);
  const canvasArea = template.canvasW * template.canvasH;
  return {
    count,
    area: total,
    coverageBp: Math.floor(total * 10000 / canvasArea),
    meanArea: meanFloor(total, count),
    medianArea: medianFloor(values),
    p90Area: nearestRank90(values),
    outliers: countOutliers(values),
    borderSum: photos.reduce((sum, photo) => sum + photo.border, 0),
  };
}

function renderReport(template, photos) {
  const metrics = computeMetrics(template, photos);
  return `SUMMARY template=${template.id} count=${metrics.count}` +
    ` area=${metrics.area} coverage_bp=${metrics.coverageBp}` +
    ` mean_area=${metrics.meanArea} median_area=${metrics.medianArea}` +
    ` p90_area=${metrics.p90Area} outliers=${metrics.outliers}` +
    ` border_sum=${metrics.borderSum}`;
}

module.exports = {
  computeMetrics,
  countOutliers,
  meanFloor,
  medianFloor,
  nearestRank90,
  renderReport,
};
