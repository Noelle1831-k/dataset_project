"use strict";

const { MODE_PAST, MODE_PLANNED } = require("./domain");

const REPORT_KEYS = ["count", "planned", "past", "days_total", "budget_total",
  "score_mean", "score_median", "score_p90", "score_max", "score_min"];

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  let index = Math.floor((values.length * pct) / 100);
  if (index >= values.length) {
    index = values.length - 1;
  }
  return values[index];
}

function evaluateMetrics(registry) {
  const trips = registry.all();
  const scores = trips.map((trip) => trip.score).sort((a, b) => a - b);
  const count = scores.length;
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  const mean = count > 0 ? Math.floor(total / count) : 0;
  let median = 0;
  if (count % 2 === 1) {
    median = scores[Math.floor(count / 2)];
  } else if (count > 0) {
    median = Math.floor((scores[count / 2 - 1] + scores[count / 2]) / 2);
  }
  const totals = registry.totals();
  return {
    count, planned: registry.countMode(MODE_PLANNED), past: registry.countMode(MODE_PAST),
    days_total: totals.days, budget_total: totals.budget, score_mean: mean,
    score_median: median, score_p90: percentile(scores, 90),
    score_max: count > 0 ? scores[count - 1] : 0,
    score_min: count > 0 ? scores[0] : 0,
  };
}

function renderReport(stats) {
  const body = REPORT_KEYS.map((key) => key + "=" + String(stats[key])).join(" ");
  return "REPORT " + body;
}

function renderRow(trip) {
  return "ROW id=" + trip.tripId + " dest=" + trip.dest + " days=" + String(trip.days) +
    " budget=" + String(trip.budget) + " mode=" + trip.mode + " score=" + String(trip.score);
}

module.exports = { percentile, evaluateMetrics, renderReport, renderRow, REPORT_KEYS };
