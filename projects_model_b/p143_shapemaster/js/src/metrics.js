"use strict";
// Integer-only aggregate statistics and REPORT formatting.
function evaluateMetrics(shapes) {
  const areas = shapes.map((shape) => shape.area()).sort((a, b) => a - b);
  const count = areas.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, min: 0, max: 0, p90: 0, layerMax: 0 };
  }
  let total = 0;
  for (const value of areas) total += value;
  const half = Math.floor(count / 2);
  const median = count % 2 === 1
    ? areas[half]
    : Math.floor((areas[half - 1] + areas[half]) / 2);
  const p90 = areas[Math.floor((9 * count + 9) / 10) - 1];
  let layerMax = 0;
  for (const shape of shapes) layerMax = Math.max(layerMax, shape.layer);
  return {
    count,
    total,
    mean: Math.floor(total / count),
    median,
    min: areas[0],
    max: areas[areas.length - 1],
    p90,
    layerMax,
  };
}

function renderReport(shapes) {
  const s = evaluateMetrics(shapes);
  return `OK REPORT count=${s.count} area_total=${s.total} area_mean=${s.mean} ` +
    `area_median=${s.median} area_min=${s.min} area_max=${s.max} ` +
    `area_p90=${s.p90} layer_max=${s.layerMax}`;
}

module.exports = { evaluateMetrics, renderReport };
