// Integer metric scoring, deterministic sorting and top-K leaderboards.

const domain = require("./domain");
const { compareIds } = require("./registry");

const METRICS = ["growth", "volatility", "mean"];

function signedDiv(numerator, denominator) {
  if (denominator <= 0) return 0;
  const magnitude = Math.floor(Math.abs(numerator) / denominator);
  return numerator >= 0 ? magnitude : -magnitude;
}

function metricValue(series, metric) {
  const count = domain.pointCount(series);
  if (metric === "growth") {
    if (count < 2) return null;
    return series.points[count - 1][1] - series.points[0][1];
  }
  if (metric === "volatility") {
    if (count < 2) return null;
    const values = domain.valuesOf(series);
    return Math.max(...values) - Math.min(...values);
  }
  if (metric === "mean") {
    if (count < 1) return null;
    let total = 0;
    for (const value of domain.valuesOf(series)) total += value;
    return signedDiv(total, count);
  }
  return null;
}

function rankSeries(seriesList, metric, topk) {
  const scored = [];
  for (const series of seriesList) {
    const value = metricValue(series, metric);
    if (value !== null) scored.push({ series, value });
  }
  scored.sort((left, right) => {
    if (left.value !== right.value) return right.value - left.value;
    return compareIds(left.series.ident, right.series.ident);
  });
  return scored.slice(0, Math.min(topk, scored.length));
}

function renderRank(ranked, metric) {
  const lines = [`OK RANK metric=${metric} n=${ranked.length}`];
  let position = 1;
  for (const item of ranked) {
    lines.push(`RANK pos=${position} id=${item.series.ident} value=${item.value} points=${item.series.points.length}`);
    position += 1;
  }
  return lines;
}

function selectSeries(seriesList, minPoints) {
  const floor = minPoints > 0 ? minPoints : 0;
  return seriesList.filter((series) => series.points.length >= floor);
}

module.exports = {
  METRICS,
  signedDiv,
  metricValue,
  rankSeries,
  renderRank,
  selectSeries,
};
