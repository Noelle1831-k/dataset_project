"use strict";

const { conditionRisk } = require("./domain");

const HIGH_RISK_CUTOFF = 6000;

function evaluateMetrics(registry) {
  const values = registry.values();
  const count = values.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, outliers: 0, symptoms: 0, highRisk: 0 };
  }
  const acuities = values.map((cond) => cond.acuity).sort((left, right) => left - right);
  let total = 0;
  for (let i = 0; i < count; i += 1) total += acuities[i];
  const mean = Math.floor(total / count);
  const median = acuities[Math.floor((count - 1) / 2)];
  const p90Index = Math.min(count - 1, Math.floor((count * 900) / 1000));
  const p90 = acuities[p90Index];
  let outliers = 0;
  for (let i = 0; i < count; i += 1) {
    const acuity = acuities[i];
    if (acuity * 2 < mean || acuity * 2 > mean * 3) outliers += 1;
  }
  let highRisk = 0;
  values.forEach((cond) => {
    if (conditionRisk(cond) >= HIGH_RISK_CUTOFF) highRisk += 1;
  });
  return {
    count, mean, median, p90, outliers,
    symptoms: registry.symptomUnion().length, highRisk,
  };
}

function renderReport(summary) {
  return `REPORT count=${summary.count} mean_acuity=${summary.mean} `
    + `median_acuity=${summary.median} p90_acuity=${summary.p90} `
    + `outliers=${summary.outliers} symptoms=${summary.symptoms} `
    + `high_risk=${summary.highRisk}`;
}

function buildReport(registry) {
  return [renderReport(evaluateMetrics(registry))];
}

module.exports = { HIGH_RISK_CUTOFF, evaluateMetrics, renderReport, buildReport };
