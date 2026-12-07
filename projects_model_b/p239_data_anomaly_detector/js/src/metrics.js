function truncDiv(numerator, denominator) {
  return Math.trunc(numerator / denominator);
}

function summarize(entity) {
  const values = entity.points.slice().sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) return { n: 0, mean: 0, median: 0, anomalies: 0, maxdev: 0, score: 0, rate: 0 };
  let total = 0;
  let maxdev = 0;
  let anomalies = 0;
  for (const value of values) {
    total += value;
    const deviation = entity.deviation(value);
    if (deviation > maxdev) maxdev = deviation;
    if (deviation > entity.threshold) anomalies += 1;
  }
  const median = count % 2 === 1 ? values[Math.floor(count / 2)] : truncDiv(values[count / 2 - 1] + values[count / 2], 2);
  const score = Math.min(10000, truncDiv(maxdev * 10000, entity.threshold));
  const rate = truncDiv(anomalies * 10000, count);
  return { n: count, mean: truncDiv(total, count), median, anomalies, maxdev, score, rate };
}

function entityScore(entity) {
  return summarize(entity).score;
}

function renderAnalysis(entity) {
  const stats = summarize(entity);
  return "OK ANALYZE id=" + entity.ident + " n=" + stats.n + " mean=" + stats.mean +
    " median=" + stats.median + " anomalies=" + stats.anomalies + " maxdev=" + stats.maxdev +
    " score=" + stats.score + " rate=" + stats.rate;
}

function renderItem(entity) {
  const stats = summarize(entity);
  return "ITEM id=" + entity.ident + " name=" + entity.name + " baseline=" + entity.baseline +
    " threshold=" + entity.threshold + " points=" + stats.n + " anomalies=" + stats.anomalies +
    " score=" + stats.score;
}

function renderSummaryLine(label, stats) {
  return label + " n=" + stats.n + " mean=" + stats.mean + " median=" + stats.median +
    " anomalies=" + stats.anomalies + " maxdev=" + stats.maxdev + " score=" + stats.score;
}

module.exports = { truncDiv, summarize, entityScore, renderAnalysis, renderItem, renderSummaryLine };
