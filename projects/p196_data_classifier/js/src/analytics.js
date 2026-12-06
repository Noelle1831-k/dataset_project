"use strict";

const query = require("./query");
const ranking = require("./ranking");

function evaluate(dataset) {
  const rows = dataset.sampleList();
  const metrics = new Map();
  for (const label of dataset.usedClasses()) {
    metrics.set(label, {
      label,
      support: 0,
      correct: 0,
      distanceSum: 0,
    });
  }
  let correct = 0;
  for (const sample of rows) {
    const selected = query.selectNeighbors(dataset, sample.features, sample.sampleId);
    if (selected.length === 0) {
      continue;
    }
    const [predicted, , meanDistance] = query.vote(selected);
    const metric = metrics.get(sample.label);
    metric.support += 1;
    metric.distanceSum += meanDistance;
    if (predicted === sample.label) {
      metric.correct += 1;
      correct += 1;
    }
  }
  const total = rows.length;
  const accuracy = total > 0 ? Math.floor((correct * 10000) / total) : 0;
  const lines = [`EVAL ${dataset.datasetId} ${correct} ${total} ${accuracy}`];
  const reportRows = [];
  for (const metric of metrics.values()) {
    const support = metric.support;
    const precision = support > 0 ? Math.floor((metric.correct * 10000) / support) : 0;
    const meanDistance = support > 0 ? Math.floor(metric.distanceSum / support) : 0;
    reportRows.push({
      label: metric.label,
      support,
      correct: metric.correct,
      precision,
      meanDistance,
    });
  }
  for (const row of ranking.rankClasses(reportRows)) {
    lines.push(`CLASS ${row.label} ${row.support} ${row.correct} ${row.precision} ${row.meanDistance}`);
  }
  return lines;
}

module.exports = { evaluate };
