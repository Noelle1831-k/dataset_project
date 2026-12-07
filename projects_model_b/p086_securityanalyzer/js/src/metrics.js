"use strict";

const domain = require("./domain");

function evaluateMetrics(values) {
  const stats = { count: 0, mean: 0, median: 0, p90: 0, spread: 0, outliers: 0 };
  if (values.length === 0) {
    return stats;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  let total = 0;
  for (let i = 0; i < size; i += 1) {
    total += ordered[i];
  }
  const mean = Math.floor(total / size);
  let index = Math.floor((9 * size) / 10);
  if (index > size - 1) {
    index = size - 1;
  }
  let outliers = 0;
  const limit = 2 * mean;
  for (let i = 0; i < size; i += 1) {
    if (ordered[i] > limit) {
      outliers += 1;
    }
  }
  stats.count = size;
  stats.mean = mean;
  stats.median = ordered[Math.floor((size - 1) / 2)];
  stats.p90 = ordered[index];
  stats.spread = ordered[size - 1] - ordered[0];
  stats.outliers = outliers;
  return stats;
}

function formatAsset(asset) {
  const risk = domain.assetRisk(asset);
  return "ASSET id=" + asset.assetId + " host=" + asset.host + " crit=" + asset.crit +
    " open=" + domain.openRows(asset).length +
    " closed=" + domain.closedCount(asset) +
    " risk=" + risk +
    " posture=" + domain.posture(asset) +
    " top=" + domain.topSeverity(asset);
}

function formatFinding(row) {
  return "FINDING asset=" + row.assetId + " cve=" + row.cve + " sev=" + row.sev +
    " cvss=" + row.cvss + " status=" + row.status + " risk=" + row.risk;
}

function formatStats(stats) {
  return "METRICS mean=" + stats.mean + " median=" + stats.median +
    " p90=" + stats.p90 + " spread=" + stats.spread + " outliers=" + stats.outliers;
}

module.exports = { evaluateMetrics, formatAsset, formatFinding, formatStats };
