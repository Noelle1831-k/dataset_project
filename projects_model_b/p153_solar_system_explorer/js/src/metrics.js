"use strict";

function entityLine(entity, children, prefix = "BODY") {
  const parts = [
    prefix,
    "id=" + entity.ident,
    "name=" + entity.name,
    "kind=" + entity.kind,
    "parent=" + entity.parent,
    "orbit_km=" + entity.orbitKm,
    "radius_km=" + entity.radiusKm,
    "period_days=" + entity.periodDays,
  ];
  if (children !== undefined) {
    parts.push("children=" + children);
  }
  return parts.join(" ");
}

function computeStats(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const count = ordered.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0, minimum: 0, maximum: 0 };
  }
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  const mean = Math.floor(total / count);
  const median = ordered[Math.floor((count - 1) / 2)];
  const index = Math.floor((90 * count + 99) / 100) - 1;
  const p90 = ordered[Math.max(0, Math.min(index, count - 1))];
  return {
    count, total, mean, median, p90,
    minimum: ordered[0], maximum: ordered[count - 1],
  };
}

function statsLine(metric, stats) {
  return [
    "STATS",
    "metric=" + metric,
    "count=" + stats.count,
    "total=" + stats.total,
    "mean=" + stats.mean,
    "median=" + stats.median,
    "p90=" + stats.p90,
    "min=" + stats.minimum,
    "max=" + stats.maximum,
  ].join(" ");
}

module.exports = { entityLine, computeStats, statsLine };
