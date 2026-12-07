"use strict";

const { MAX_BPS } = require("./domain");

function meanBps(scores) {
  if (scores.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < scores.length; i += 1) {
    total += scores[i];
  }
  return Math.floor(total / scores.length);
}

function sortedCopy(scores) {
  const copy = scores.slice();
  copy.sort((left, right) => left - right);
  return copy;
}

function medianBps(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = sortedCopy(scores);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentileBps(scores, pct) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = sortedCopy(scores);
  let index = Math.floor(((ordered.length - 1) * pct) / 100);
  if (index < 0) {
    index = 0;
  }
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function spreadBps(scores) {
  if (scores.length === 0) {
    return { low: 0, high: 0 };
  }
  let low = scores[0];
  let high = scores[0];
  for (let i = 1; i < scores.length; i += 1) {
    if (scores[i] < low) {
      low = scores[i];
    }
    if (scores[i] > high) {
      high = scores[i];
    }
  }
  return { low, high };
}

function outlierIds(registry, low, high) {
  const found = [];
  registry.items.forEach((trip) => {
    if (trip.score < low || trip.score > high) {
      found.push(trip.tripId);
    }
  });
  found.sort((left, right) => left - right);
  return found;
}

function computeReport(registry) {
  const trips = registry.ordered(false);
  const scores = trips.map((trip) => trip.score);
  const bounds = spreadBps(scores);
  const totals = registry.totals();
  return {
    count: trips.length,
    dist_total: totals.dist,
    mins_total: totals.mins,
    budget_total: totals.budget,
    burned: registry.closedBudget(),
    score_mean: meanBps(scores),
    score_median: medianBps(scores),
    score_p90: percentileBps(scores, 90),
    score_min: bounds.low,
    score_max: bounds.high,
  };
}

const REPORT_KEYS = [
  "count",
  "dist_total",
  "mins_total",
  "budget_total",
  "burned",
  "score_mean",
  "score_median",
  "score_p90",
  "score_min",
  "score_max",
];

function renderReport(stats) {
  const parts = ["REPORT"];
  for (let i = 0; i < REPORT_KEYS.length; i += 1) {
    const key = REPORT_KEYS[i];
    parts.push(key + "=" + stats[key]);
  }
  return parts.join(" ");
}

function renderTrip(trip) {
  return "TRIP id=" + trip.tripId +
    " name=" + trip.name +
    " route=" + trip.route +
    " dist=" + trip.dist +
    " mins=" + trip.mins +
    " budget=" + trip.budget +
    " status=" + trip.status +
    " score=" + trip.score;
}

function renderRank(rank, trip) {
  const score = Math.min(trip.score, MAX_BPS);
  return "RANK rank=" + rank + " id=" + trip.tripId + " name=" + trip.name + " score=" + score;
}

function renderInspect(trip, depth) {
  return renderTrip(trip) + " depth=" + depth;
}

module.exports = {
  meanBps,
  medianBps,
  percentileBps,
  spreadBps,
  outlierIds,
  computeReport,
  renderReport,
  renderTrip,
  renderRank,
  renderInspect,
  REPORT_KEYS,
};
