"use strict";

const domain = require("./domain");

function alertCount(registry) {
  return registry.alertCount();
}

function summary(registry) {
  const total = registry.size();
  const counts = registry.stateCounts();
  const scores = registry.allAssets().map((asset) => domain.riskOf(asset));
  scores.sort((left, right) => left - right);
  if (total === 0) {
    return { total: 0, safe: 0, watch: 0, alert: 0, mean: 0, median: 0, p90: 0, max: 0 };
  }
  const totalScore = scores.reduce((accumulator, value) => accumulator + value, 0);
  let index = Math.floor((90 * total + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= total) {
    index = total - 1;
  }
  return {
    total,
    safe: counts.safe,
    watch: counts.watch,
    alert: counts.alert,
    mean: Math.floor(totalScore / total),
    median: scores[Math.floor(total / 2)],
    p90: scores[index],
    max: scores[scores.length - 1],
  };
}

function formatSummary(values) {
  return "SUMMARY total=" + values.total + " safe=" + values.safe + " watch=" + values.watch +
    " alert=" + values.alert + " mean=" + values.mean + " median=" + values.median +
    " p90=" + values.p90 + " max=" + values.max;
}

function formatAsset(asset) {
  return "ASSET id=" + asset.assetId + " kind=" + asset.kind + " risk=" + domain.riskOf(asset) +
    " status=" + domain.statusOf(asset);
}

function formatRank(rank, asset) {
  return "RANK rank=" + rank + " id=" + asset.assetId + " risk=" + domain.riskOf(asset) +
    " status=" + domain.statusOf(asset);
}

function formatReport(asset) {
  return "REPORT id=" + asset.assetId + " kind=" + asset.kind + " criticality=" + asset.criticality +
    " exposure=" + asset.exposure + " threat=" + asset.threat + " risk=" + domain.riskOf(asset) +
    " status=" + domain.statusOf(asset);
}

function stateLabel(score) {
  return domain.classify(score);
}

module.exports = {
  alertCount,
  summary,
  formatSummary,
  formatAsset,
  formatRank,
  formatReport,
  stateLabel,
};
