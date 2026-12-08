// Deterministic integer statistics and the canonical STATS formatter.

const { frameArea } = require("./domain");

function meanInt(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentileNearest(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  let rank = Math.floor((percent * ordered.length + 99) / 100);
  if (rank < 1) rank = 1;
  if (rank > ordered.length) rank = ordered.length;
  return ordered[rank - 1];
}

function evaluateMetrics(frames) {
  const ratings = frames.map((frame) => frame.rating);
  const areas = frames.map((frame) => frameArea(frame));
  return {
    count: frames.length,
    mean_rating: meanInt(ratings),
    median_rating: lowerMedian(ratings),
    p90_rating: percentileNearest(ratings, 90),
    min_area: areas.length === 0 ? 0 : Math.min(...areas),
    max_area: areas.length === 0 ? 0 : Math.max(...areas),
    mean_area: meanInt(areas),
  };
}

function formatStats(frames) {
  const stats = evaluateMetrics(frames);
  return `STATS count=${stats.count} mean_rating=${stats.mean_rating} ` +
    `median_rating=${stats.median_rating} p90_rating=${stats.p90_rating} ` +
    `min_area=${stats.min_area} max_area=${stats.max_area} ` +
    `mean_area=${stats.mean_area}`;
}

module.exports = { meanInt, lowerMedian, percentileNearest, evaluateMetrics, formatStats };
