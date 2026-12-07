"use strict";

const { classify, OUTLIER_FLOOR } = require("./domain");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let rank = Math.floor((9 * ordered.length + 9) / 10) - 1;
  if (rank < 0) {
    rank = 0;
  }
  return ordered[rank];
}

function reportLines(repo) {
  const active = repo.active();
  if (active.length === 0) {
    return [
      "OK REPORT",
      "TOTAL limit=0 spent=0 usage_bp=0",
      "MEAN usage_bp=0",
      "MEDIAN usage_bp=0",
      "P90 usage_bp=0",
      "OUTLIERS count=0",
      "STATUS under=0 near=0 over=0",
      "TOP id=- usage_bp=0 limit=0",
    ];
  }
  let limitTotal = 0;
  let spentTotal = 0;
  const usages = [];
  const counts = { UNDER: 0, NEAR: 0, OVER: 0 };
  for (const budget of active) {
    const { bp, state } = classify(budget);
    limitTotal += budget.limit;
    spentTotal += budget.spent;
    usages.push(bp);
    counts[state] += 1;
  }
  const aggregate = Math.floor((spentTotal * 10000) / limitTotal);
  const mean = Math.floor(usages.reduce((total, value) => total + value, 0) / usages.length);
  let outliers = 0;
  for (const bp of usages) {
    if (bp >= OUTLIER_FLOOR) {
      outliers += 1;
    }
  }
  const best = active.slice().sort((left, right) => {
    const a = classify(left).bp;
    const b = classify(right).bp;
    if (a !== b) {
      return b - a;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  })[0];
  const bestBp = classify(best).bp;
  return [
    "OK REPORT",
    `TOTAL limit=${limitTotal} spent=${spentTotal} usage_bp=${aggregate}`,
    `MEAN usage_bp=${mean}`,
    `MEDIAN usage_bp=${median(usages)}`,
    `P90 usage_bp=${percentile90(usages)}`,
    `OUTLIERS count=${outliers}`,
    `STATUS under=${counts.UNDER} near=${counts.NEAR} over=${counts.OVER}`,
    `TOP id=${best.id} usage_bp=${bestBp} limit=${best.limit}`,
  ];
}

module.exports = { median, percentile90, reportLines };
