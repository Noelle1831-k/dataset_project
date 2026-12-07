"use strict";

const { KINDS } = require("./domain");

const CANVAS_AREA = 1000 * 1000;

function percentileIndex(count, numerator, denominator) {
  let index = Math.floor((numerator * count + denominator - 1) / denominator) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index > count - 1) {
    index = count - 1;
  }
  return index;
}

function medianWidth(widths) {
  const size = widths.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return widths[middle];
  }
  return Math.floor((widths[middle - 1] + widths[middle]) / 2);
}

function evaluateMetrics(registry) {
  const elements = registry.elements();
  const totals = registry.totals();
  const widths = elements.map((element) => element.w).sort((a, b) => a - b);
  const totalWidth = widths.reduce((sum, width) => sum + width, 0);
  const meanWidth = totals.elements === 0 ? 0 : Math.floor(totalWidth / totals.elements);
  let outliers = 0;
  for (const width of widths) {
    if (width > meanWidth) {
      outliers += 1;
    }
  }
  return {
    elements: totals.elements,
    edges: totals.edges,
    rev: registry.rev,
    area: totals.area,
    meanw: meanWidth,
    medianw: medianWidth(widths),
    p90w: widths.length === 0 ? 0 : widths[percentileIndex(widths.length, 9, 10)],
    outliers,
    densityBp: Math.floor((totals.area * 10000) / CANVAS_AREA),
  };
}

function kindHistogram(registry) {
  const rows = [];
  const elements = registry.elements();
  for (const kind of KINDS) {
    let count = 0;
    let area = 0;
    for (const element of elements) {
      if (element.kind === kind) {
        count += 1;
        area += element.w * element.h;
      }
    }
    if (count > 0) {
      rows.push({ kind, count, area });
    }
  }
  return rows;
}

function renderReport(registry) {
  const stats = evaluateMetrics(registry);
  const lines = [`OK REPORT elements=${stats.elements} edges=${stats.edges} ` +
    `rev=${stats.rev} area=${stats.area} meanw=${stats.meanw} ` +
    `medianw=${stats.medianw} p90w=${stats.p90w} outliers=${stats.outliers} ` +
    `density_bp=${stats.densityBp}`];
  for (const row of kindHistogram(registry)) {
    lines.push(`KIND kind=${row.kind} count=${row.count} area=${row.area}`);
  }
  return lines;
}

module.exports = {
  percentileIndex,
  medianWidth,
  evaluateMetrics,
  kindHistogram,
  renderReport,
};
