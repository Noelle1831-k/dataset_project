// Integer-only statistical rollups and canonical output records.
function floorMean(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function formatAsset(asset) {
  return `ASSET id=${asset.id} kind=${asset.kind} palette=${asset.palette} `
    + `complexity=${asset.complexity} score=${asset.score} status=${asset.status} rev=${asset.rev}`;
}

function formatRank(rank, asset) {
  return `RANK rank=${rank} id=${asset.id} score=${asset.score} complexity=${asset.complexity}`;
}

function evaluateMetrics(registry) {
  const counts = registry.statusCounts();
  const assets = registry.allAssets();
  const scores = assets.map((asset) => asset.score);
  return `REPORT total=${assets.length} draft=${counts.DRAFT} review=${counts.REVIEW} `
    + `approved=${counts.APPROVED} archived=${counts.ARCHIVED} `
    + `avg_score=${floorMean(scores)} median_score=${median(scores)} `
    + `max_score=${scores.length ? Math.max(...scores) : 0} alerts=${registry.getAlerts()}`;
}

module.exports = { floorMean, median, formatAsset, formatRank, evaluateMetrics };
