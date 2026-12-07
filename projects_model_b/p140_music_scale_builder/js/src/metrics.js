// Integer rollups and stable report formatting.
"use strict";

const { scaleSpan } = require("./domain");

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor(((values.length - 1) * percent) / 100);
  return values[index];
}

function summarize(scale) {
  const values = Array.from(scale.pitches.keys()).sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) {
    return { count: 0, distinct: 0, min: 0, max: 0, span: 0, mean: 0, medianX2: 0, p25: 0, p75: 0, outliers: 0 };
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const middle = Math.floor(count / 2);
  const medianX2 = count % 2 === 1 ? values[middle] * 2 : values[middle - 1] + values[middle];
  let outliers = 0;
  for (const value of values) {
    if (Math.abs(value * 2 - medianX2) > 24) {
      outliers += 1;
    }
  }
  const labels = new Set();
  for (const pitch of values) {
    labels.add(scale.pitches.get(pitch));
  }
  return {
    count,
    distinct: labels.size,
    min: values[0],
    max: values[count - 1],
    span: scaleSpan(scale),
    mean: Math.floor(total / count),
    medianX2,
    p25: percentile(values, 25),
    p75: percentile(values, 75),
    outliers,
  };
}

function reportLine(scale) {
  const stats = summarize(scale);
  return "REPORT id=" + scale.sid
    + " count=" + stats.count
    + " distinct=" + stats.distinct
    + " min=" + stats.min
    + " max=" + stats.max
    + " span=" + stats.span
    + " mean=" + stats.mean
    + " median_x2=" + stats.medianX2
    + " p25=" + stats.p25
    + " p75=" + stats.p75
    + " outliers=" + stats.outliers;
}

function inspectLine(scale) {
  const pitches = Array.from(scale.pitches.keys()).sort((a, b) => a - b);
  return "INSPECT id=" + scale.sid
    + " name=" + scale.name
    + " root=" + scale.root
    + " octaves=" + scale.octaves
    + " count=" + pitches.length
    + " pitches=" + pitches.map((pitch) => String(pitch)).join(",");
}

module.exports = { percentile, summarize, reportLine, inspectLine };
