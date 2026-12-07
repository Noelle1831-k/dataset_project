"use strict";
const search = require("./search");
const domain = require("./domain");

function meanInt(values) {
  let total = 0;
  for (const value of values) total += value;
  return values.length ? Math.floor(total / values.length) : 0;
}

function medianInt(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileInt(values, percent) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) * percent / 100)];
}

function buildReport(registry) {
  const roads = registry.ordered(), counts = registry.counts();
  const congestion = roads.map((road) => domain.congestionBps(road));
  const minutes = roads.map((road) => domain.travelMinutes(road));
  return [`OK REPORT total=${counts.total} open=${counts.open} closed=${counts.closed} ` +
    `mean_congestion_bps=${meanInt(congestion)} median_minutes=${medianInt(minutes)} ` +
    `top=${search.renderTop(registry, 3)}`];
}

function evaluateMetrics(registry) {
  const values = registry.ordered().map((road) => require("./domain").travelMinutes(road));
  return { p50: percentileInt(values, 50), p90: percentileInt(values, 90) };
}

module.exports = { meanInt, medianInt, percentileInt, buildReport, evaluateMetrics };
