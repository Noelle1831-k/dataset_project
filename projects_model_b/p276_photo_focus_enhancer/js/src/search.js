"use strict";

const { evaluateMetrics, renderRow } = require("./metrics");

function collectRows(registry, key, low, high) {
  const rows = [];
  for (const asset of registry.list()) {
    if (asset.samples.length === 0) {
      continue;
    }
    const stats = evaluateMetrics(asset.samples, asset.base, asset.intensity);
    const value = stats[key];
    if (value < low || value > high) {
      continue;
    }
    rows.push({ value, ident: asset.ident, stats });
  }
  return rows;
}

function orderRows(rows, direction) {
  const descending = direction === "desc";
  rows.sort((left, right) => {
    const delta = descending ? right.value - left.value : left.value - right.value;
    if (delta !== 0) {
      return delta;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    return left.ident > right.ident ? 1 : 0;
  });
  return rows;
}

function topK(rows, limit) {
  return limit > 0 ? rows.slice(0, limit) : rows;
}

function renderRows(registry, rows) {
  const lines = [];
  for (const row of rows) {
    const asset = registry.find(row.ident);
    if (asset) {
      lines.push(renderRow(asset, row.stats));
    }
  }
  return lines;
}

module.exports = { collectRows, orderRows, topK, renderRows };
