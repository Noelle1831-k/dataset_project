"use strict";

// Integer-only statistics and canonical PaintPal report rendering.

const { BRUSHES } = require("./domain");

function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) {
    return 0;
  }
  const index = Math.floor((90 * ordered.length - 1) / 100);
  return ordered[index];
}

function evaluateMetrics(registry, engine) {
  const rows = registry.values();
  const total = rows.length;
  let opacityTotal = 0;
  let sizeTotal = 0;
  let minSize = 0;
  let maxSize = 0;
  const opacities = [];
  const sizes = [];
  for (const row of rows) {
    opacityTotal += row.opacity;
    sizeTotal += row.size;
    opacities.push(row.opacity);
    sizes.push(row.size);
  }
  if (sizes.length > 0) {
    minSize = Math.min(...sizes);
    maxSize = Math.max(...sizes);
  }
  const mean = total > 0 ? Math.floor(opacityTotal / total) : 0;
  const alerts = engine.alertCounts();
  const brushes = registry.countByBrush();
  const lines = [
    `REPORT total=${total}`,
    `OPACITY mean=${mean} median=${median(opacities)} p90=${percentile90(opacities)}`,
    `OPACITY low=${alerts.low} high=${alerts.high}`,
    `SIZE total=${sizeTotal} min=${minSize} max=${maxSize}`,
    `ALERT oversize=${alerts.oversize}`,
  ];
  const breakdown = BRUSHES.map((brush) => `${brush}=${brushes[brush]}`);
  lines.push("BRUSH " + breakdown.join(" "));
  return lines;
}

module.exports = { evaluateMetrics, median, percentile90 };
