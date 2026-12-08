"use strict";

const domain = require("./domain");

function evaluateMetrics(entities) {
  const values = entities.map(domain.scoreOf).sort((left, right) => left - right);
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = count > 0 ? Math.floor(total / count) : 0;
  let median = 0;
  if (count === 1) {
    median = values[0];
  } else if (count > 1) {
    const middle = Math.floor(count / 2);
    median = count % 2 === 1
      ? values[middle]
      : Math.floor((values[middle - 1] + values[middle]) / 2);
  }
  const p90 = count > 0 ? values[Math.floor(((count - 1) * 9) / 10)] : 0;
  let outliers = 0;
  for (const value of values) {
    if (value > mean + domain.OUTLIER_DELTA) {
      outliers += 1;
    }
  }
  let bytes = 0;
  for (const entity of entities) {
    bytes += entity.nbytes;
  }
  return { count, mean, median, p90, outliers, bytes };
}

function renderReport(entities, scope) {
  const summary = evaluateMetrics(entities);
  return `OK REPORT scope=${scope} count=${summary.count} mean=${summary.mean} `
    + `median=${summary.median} p90=${summary.p90} `
    + `outliers=${summary.outliers} bytes=${summary.bytes}`;
}

module.exports = { evaluateMetrics, renderReport };
