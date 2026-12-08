"use strict";

const MAX_DATASETS = 32;
const MAX_ROWS = 300;
const MIN_K = 1;
const MAX_K = 15;

function createDataset(ident, target, k) {
  return {
    ident,
    target,
    k,
    rows: [],
    trained: false,
    maeBp: 0,
    exact: 0,
    hasEval: false,
  };
}

function cloneRow(row) {
  return { feats: row.feats.slice(), label: row.label, index: row.index };
}

function cloneDataset(dataset) {
  return {
    ident: dataset.ident,
    target: dataset.target,
    k: dataset.k,
    rows: dataset.rows.map(cloneRow),
    trained: dataset.trained,
    maeBp: dataset.maeBp,
    exact: dataset.exact,
    hasEval: dataset.hasEval,
  };
}

function adoptDataset(dataset, snapshot) {
  dataset.target = snapshot.target;
  dataset.k = snapshot.k;
  dataset.rows = snapshot.rows.map(cloneRow);
  dataset.trained = snapshot.trained;
  dataset.maeBp = snapshot.maeBp;
  dataset.exact = snapshot.exact;
  dataset.hasEval = snapshot.hasEval;
}

function invalidate(dataset) {
  dataset.trained = false;
  dataset.maeBp = 0;
  dataset.exact = 0;
  dataset.hasEval = false;
}

function widthOf(dataset) {
  return dataset.rows.length > 0 ? dataset.rows[0].feats.length : 0;
}

function roundHalfAway(numerator, denominator) {
  if (denominator <= 0) return 0;
  const negative = numerator < 0;
  const absolute = Math.abs(numerator);
  const value = Math.floor((2 * absolute + denominator) / (2 * denominator));
  return negative ? -value : value;
}

function checkNewDataset(ident, target, k, existing, count) {
  if (ident === null || target === null || k === null) return "BAD_ARG";
  if (existing) return "EXISTS";
  if (count >= MAX_DATASETS) return "LIMIT";
  return null;
}

function checkNewRow(dataset, feats, label) {
  if (feats === null || label === null) return "BAD_ARG";
  if (dataset.rows.length >= MAX_ROWS) return "LIMIT";
  const width = widthOf(dataset);
  if (width > 0 && feats.length !== width) return "BAD_ARG";
  return null;
}

module.exports = {
  MAX_DATASETS,
  MAX_ROWS,
  MIN_K,
  MAX_K,
  createDataset,
  cloneDataset,
  adoptDataset,
  invalidate,
  widthOf,
  roundHalfAway,
  checkNewDataset,
  checkNewRow,
};
