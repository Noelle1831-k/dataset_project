"use strict";

const { predict } = require("./domain");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const mid = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function nearestRank(values, numerator, denominator) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor((numerator * values.length + denominator - 1)
    / denominator) - 1;
  return values[index];
}

function evaluateMetrics(registry, hour, alerts) {
  const values = [];
  for (const segment of registry.openSegments()) {
    values.push(predict(segment, hour).delay);
  }
  values.sort((left, right) => left - right);
  let totalDelay = 0;
  for (const value of values) {
    totalDelay += value;
  }
  const count = values.length;
  let congested = 0;
  for (const value of values) {
    if (value >= 300) {
      congested += 1;
    }
  }
  return {
    total: registry.count(),
    open: count,
    closed: registry.count() - count,
    alerts,
    meanTenths: count ? Math.floor(totalDelay * 10 / count) : 0,
    median: median(values),
    p90: nearestRank(values, 9, 10),
    max: count ? values[count - 1] : 0,
    congested
  };
}

function formatFilter(corridor, hour, maxDelay, rows) {
  const ids = rows.length ? rows.map((row) => row.id).join(",") : "-";
  return `FILTER corridor=${corridor} hour=${hour} max_delay=${maxDelay}`
    + ` count=${rows.length} ids=${ids}`;
}

function formatLeaderboard(hour, limit, rows, total) {
  const lines = [`LEADERBOARD hour=${hour} k=${limit} count=${rows.length} total=${total}`];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(`RANK rank=${i + 1} id=${row.id} delay_sec=${row.delay} level=${row.level}`);
  }
  return lines;
}

function formatReport(hour, stats) {
  return `REPORT hour=${hour} total=${stats.total} open=${stats.open}`
    + ` closed=${stats.closed} alerts=${stats.alerts}`
    + ` mean_delay_tenths=${stats.meanTenths} median_delay=${stats.median}`
    + ` p90_delay=${stats.p90} max_delay=${stats.max} congested=${stats.congested}`;
}

module.exports = {
  median, nearestRank, evaluateMetrics, formatFilter, formatLeaderboard, formatReport
};
