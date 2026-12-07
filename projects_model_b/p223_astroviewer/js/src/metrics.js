"use strict";

const { LexError } = require("./lexer");
const { KIND_ORDER, OUTLIER_DELTA, VISIBLE_MAG } = require("./domain");

function truncDiv(num, den) {
  if (den <= 0) {
    throw new LexError("ARG");
  }
  if (num >= 0) {
    return Math.floor(num / den);
  }
  return -Math.floor(-num / den);
}

function medianOf(values) {
  const n = values.length;
  if (n % 2 === 1) {
    return values[(n - 1) / 2];
  }
  return truncDiv(values[n / 2 - 1] + values[n / 2], 2);
}

function percentileOf(values, pct) {
  const n = values.length;
  let rank = Math.floor((pct * n + 99) / 100);
  if (rank < 1) {
    rank = 1;
  }
  if (rank > n) {
    rank = n;
  }
  return values[rank - 1];
}

function collectSample(registry) {
  const mags = registry.allEntities().map((ent) => ent.mag);
  mags.sort((left, right) => left - right);
  let total = 0;
  for (let i = 0; i < mags.length; i += 1) {
    total += mags[i];
  }
  return { mags, total };
}

function evaluateMetrics(registry) {
  const sample = collectSample(registry);
  const n = sample.mags.length;
  const summary = {
    total: n,
    meanX100: truncDiv(sample.total * 100, n),
    median: medianOf(sample.mags),
    p90: percentileOf(sample.mags, 90),
    visible: 0,
    outliers: 0,
    kinds: [],
  };
  for (const mag of sample.mags) {
    if (mag <= VISIBLE_MAG) {
      summary.visible += 1;
    }
    const delta = Math.abs(mag - summary.median);
    if (delta > OUTLIER_DELTA) {
      summary.outliers += 1;
    }
  }
  for (const kind of KIND_ORDER) {
    summary.kinds.push(registry.countOf(kind));
  }
  return summary;
}

function createReport(registry) {
  function run(tokens) {
    if (tokens.length > 0) {
      throw new LexError("SYNTAX");
    }
    if (registry.size() === 0) {
      throw new LexError("EMPTY");
    }
    const report = evaluateMetrics(registry);
    const head = "OK REPORT total=" + report.total
      + " stars=" + report.kinds[0] + " planets=" + report.kinds[1]
      + " galaxies=" + report.kinds[2] + " nebulas=" + report.kinds[3]
      + " clusters=" + report.kinds[4];
    const stat = "STAT mag_mean_x100=" + report.meanX100
      + " mag_median_x10=" + report.median + " p90_x10=" + report.p90
      + " visible=" + report.visible + " faint=" + (report.total - report.visible)
      + " outliers=" + report.outliers;
    return [head, stat, "END REPORT"];
  }
  return { run };
}

module.exports = {
  truncDiv, medianOf, percentileOf, collectSample, evaluateMetrics, createReport,
};
