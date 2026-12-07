"use strict";

const { OUTLIER_RISK, CLEAN_MAX, SUSPECT_MAX, statusOf, sealFlag } = require("./domain");

function computeStats(records) {
  let total = 0;
  let clean = 0;
  let suspect = 0;
  let infected = 0;
  let quarantined = 0;
  let outliers = 0;
  let driftedCount = 0;
  let sum = 0;
  const risks = [];
  for (const record of records) {
    total += 1;
    sum += record.risk;
    risks.push(record.risk);
    if (record.risk <= CLEAN_MAX) clean += 1;
    else if (record.risk <= SUSPECT_MAX) suspect += 1;
    else infected += 1;
    if (record.quarantine) quarantined += 1;
    if (record.risk >= OUTLIER_RISK) outliers += 1;
    if (sealFlag(record) === 1) driftedCount += 1;
  }
  if (total === 0) {
    return {
      total: 0, clean: 0, suspect: 0, infected: 0, quarantined: 0,
      mean: 0, median: 0, p90: 0, max: 0, outliers: 0, drifted: 0,
    };
  }
  risks.sort((a, b) => a - b);
  return {
    total: total,
    clean: clean,
    suspect: suspect,
    infected: infected,
    quarantined: quarantined,
    mean: Math.floor(sum / total),
    median: risks[Math.floor((total - 1) / 2)],
    p90: risks[Math.floor((9 * (total - 1)) / 10)],
    max: risks[total - 1],
    outliers: outliers,
    drifted: driftedCount,
  };
}

function formatReport(stats) {
  return [
    "count=" + stats.total,
    "clean=" + stats.clean + " suspect=" + stats.suspect + " infected=" + stats.infected + " quarantined=" + stats.quarantined,
    "meanrisk=" + stats.mean,
    "medianrisk=" + stats.median,
    "p90risk=" + stats.p90,
    "maxrisk=" + stats.max,
    "outliers=" + stats.outliers,
    "drifted=" + stats.drifted,
  ];
}

function formatRecord(record) {
  return [
    "id=" + record.id,
    "path=" + record.path,
    "size=" + record.sizeKb,
    "risk=" + record.risk,
    "status=" + statusOf(record),
    "quarantine=" + record.quarantine,
    "digest=" + record.digest,
    "drift=" + sealFlag(record),
  ].join(" ");
}

module.exports = { computeStats, formatReport, formatRecord };
