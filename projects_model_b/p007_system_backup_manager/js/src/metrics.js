"use strict";

const { MODE_FULL, effectiveMb } = require("./domain");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90Of(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  let index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  return ordered[index];
}

function computeMetrics(items) {
  const sizes = items.map((archive) => archive.size);
  let units = 0;
  for (const archive of items) {
    units += effectiveMb(archive);
  }
  const total = sizes.reduce((acc, value) => acc + value, 0);
  const count = items.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = medianOf(sizes);
  const p90 = p90Of(sizes);
  let outliers = 0;
  if (median > 0) {
    for (const size of sizes) {
      if (size > 2 * median) {
        outliers += 1;
      }
    }
  }
  let full = 0;
  for (const archive of items) {
    if (archive.mode === MODE_FULL) {
      full += 1;
    }
  }
  return {
    count,
    total,
    units,
    mean,
    median,
    p90,
    max: sizes.length > 0 ? Math.max(...sizes) : 0,
    min: sizes.length > 0 ? Math.min(...sizes) : 0,
    outliers,
    full,
    incr: count - full,
  };
}

function renderReport(bundle) {
  return [
    "REPORT", bundle.count, bundle.total, bundle.units, bundle.mean,
    bundle.median, bundle.p90, bundle.max, bundle.min, bundle.outliers,
    bundle.full, bundle.incr,
  ].join(" ");
}

function renderRows(rows) {
  const lines = ["FILTER " + rows.length];
  for (const archive of rows) {
    lines.push("ROW " + archive.ident + " " + archive.target + " " +
      archive.mode + " " + archive.size + " " + archive.ratio);
  }
  return lines;
}

module.exports = { computeMetrics, renderReport, renderRows, medianOf, p90Of };
