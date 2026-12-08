"use strict";

const domain = require("./domain");

function manhattan(feats, row) {
  let total = 0;
  for (let pos = 0; pos < feats.length; pos += 1) {
    total += Math.abs(feats[pos] - row.feats[pos]);
  }
  return total;
}

function rankNeighbors(feats, rows, limit, excludeIndex) {
  const candidates = [];
  for (const row of rows) {
    if (row.index === excludeIndex) continue;
    candidates.push([manhattan(feats, row), row.label, row.index, row]);
  }
  candidates.sort((left, right) => {
    if (left[0] !== right[0]) return left[0] - right[0];
    if (left[1] !== right[1]) return left[1] - right[1];
    return left[2] - right[2];
  });
  return candidates.slice(0, Math.max(0, limit));
}

function byErrorThenId(datasets) {
  return datasets.slice().sort((left, right) => {
    if (left.maeBp !== right.maeBp) return left.maeBp - right.maeBp;
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  });
}

function bestRow(rows) {
  if (rows.length === 0) return null;
  let best = rows[0];
  for (const row of rows) {
    if (row.label < best.label || (row.label === best.label && row.index < best.index)) best = row;
  }
  return best;
}

function matchesTarget(dataset, target) {
  return dataset.target.toLowerCase() === target.toLowerCase();
}

function selectTargets(datasets, target) {
  return datasets.filter((dataset) => matchesTarget(dataset, target));
}

function clampWindow(items, limit) {
  return limit <= 0 ? [] : items.slice(0, limit);
}

function distanceSum(neighbors) {
  let total = 0;
  for (const item of neighbors) total += item[0];
  return total;
}

function featureBounds(rows) {
  if (rows.length === 0) return [];
  const width = rows[0].feats.length;
  const ranges = [];
  for (let col = 0; col < width; col += 1) {
    const values = rows.map((row) => row.feats[col]);
    ranges.push([Math.min(...values), Math.max(...values)]);
  }
  return ranges;
}

function labelsOf(rows) {
  return rows.map((row) => row.label);
}

function validateWidth(rows) {
  if (rows.length === 0) return true;
  const width = rows[0].feats.length;
  return rows.every((row) => row.feats.length === width && width > 0 && width <= domain.MAX_FEATURES);
}

module.exports = {
  manhattan,
  rankNeighbors,
  byErrorThenId,
  bestRow,
  matchesTarget,
  selectTargets,
  clampWindow,
  distanceSum,
  featureBounds,
  labelsOf,
  validateWidth,
};
