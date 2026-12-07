"use strict";

const { presentValues } = require("./domain");
const { CommandError, decodeInt } = require("./lexer");

function truncRatio(numerator, denominator) {
  if (denominator === 0) return 0;
  return Math.trunc(numerator / denominator);
}

function summarize(dataset, band = 0) {
  const values = presentValues(dataset);
  const count = dataset.values.length;
  const present = values.length;
  const missing = count - present;
  const missingBp = count === 0 ? 0 : Math.floor((missing * 10000) / count);
  let total = 0;
  for (const value of values) total += value;
  const meanX100 = truncRatio(total * 100, present);
  const ordered = values.slice().sort((left, right) => left - right);
  let medianX100 = 0;
  let minimum = 0;
  let maximum = 0;
  if (ordered.length > 0) {
    minimum = ordered[0];
    maximum = ordered[ordered.length - 1];
    if (present % 2 === 1) {
      medianX100 = ordered[Math.floor(present / 2)] * 100;
    } else {
      medianX100 = (ordered[present / 2 - 1] + ordered[present / 2]) * 50;
    }
  }
  let outliers = 0;
  for (const value of values) {
    if (Math.abs(value * 100 - meanX100) > band * 100) outliers += 1;
  }
  return {
    count,
    present,
    missing,
    missing_bp: missingBp,
    mean_x100: meanX100,
    median_x100: medianX100,
    min: minimum,
    max: maximum,
    range: maximum - minimum,
    outliers,
  };
}

function metricValue(stats, metric) {
  if (metric === "mean") return stats.mean_x100;
  if (metric === "median") return stats.median_x100;
  if (metric === "missing") return stats.missing_bp;
  if (metric === "range") return stats.range;
  if (metric === "outliers") return stats.outliers;
  throw new CommandError("BAD_ARG");
}

function formatProfile(dataset, band) {
  const stats = summarize(dataset, band);
  return `OK PROFILE id=${dataset.ident} count=${stats.count} present=${stats.present} ` +
    `missing=${stats.missing} missing_bp=${stats.missing_bp} mean_x100=${stats.mean_x100} ` +
    `median_x100=${stats.median_x100} min=${stats.min} max=${stats.max} ` +
    `range=${stats.range} outliers=${stats.outliers}`;
}

function decodeBand(params) {
  if (!Object.prototype.hasOwnProperty.call(params, "band")) return 0;
  return decodeInt(params.band, "band", 0, 1000000000);
}

module.exports = { summarize, metricValue, formatProfile, decodeBand };
