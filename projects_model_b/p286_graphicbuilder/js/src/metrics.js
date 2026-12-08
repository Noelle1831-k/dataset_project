"use strict";
const domain = require("./domain");

function evaluateMetrics(repo) {
  const shapes = repo.allShapes();
  const count = shapes.length;
  if (count === 0) {
    return { count: 0, totalArea: 0, meanArea: 0, medianArea: 0,
      maxArea: 0, minArea: 0, totalFill: 0 };
  }
  const areas = shapes.map((shape) => domain.areaOf(shape)).sort((a, b) => a - b);
  let totalArea = 0;
  let totalFill = 0;
  for (const area of areas) totalArea += area;
  for (const shape of shapes) totalFill += shape.fill;
  return {
    count,
    totalArea,
    meanArea: Math.floor(totalArea / count),
    medianArea: areas[Math.floor((count - 1) / 2)],
    maxArea: areas[areas.length - 1],
    minArea: areas[0],
    totalFill,
  };
}

function renderReport(repo) {
  const stats = evaluateMetrics(repo);
  return "REPORT count=" + stats.count + " total_area=" + stats.totalArea +
    " mean_area=" + stats.meanArea + " median_area=" + stats.medianArea +
    " max_area=" + stats.maxArea + " min_area=" + stats.minArea +
    " total_fill=" + stats.totalFill;
}

module.exports = { evaluateMetrics, renderReport };
