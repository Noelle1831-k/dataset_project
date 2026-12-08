"use strict";

const { planTotals } = require("./metrics");

const METRICS = Object.freeze(["VOLUME", "STRAIN", "SESSIONS"]);

function metricValue(plan, metric) {
  const totals = planTotals(plan);
  if (metric === "VOLUME") {
    return totals.volume;
  }
  if (metric === "STRAIN") {
    return totals.strain;
  }
  return totals.count;
}

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rankPlans(registry, sport, metric, limit) {
  const selected = registry
    .bySport(sport)
    .map((plan) => [plan, metricValue(plan, metric)]);
  selected.sort((left, right) => {
    const scoreOrder = right[1] - left[1];
    if (scoreOrder !== 0) {
      return scoreOrder;
    }
    return compareId(left[0].planId, right[0].planId);
  });
  return selected.slice(0, limit);
}

function filterSessions(plan, minimumStrain) {
  return plan.sessions.filter((item) => item.strain >= minimumStrain);
}

function sportSummary(registry) {
  const counts = {};
  for (const plan of registry.allPlans()) {
    counts[plan.sport] = (counts[plan.sport] || 0) + 1;
  }
  return counts;
}

module.exports = {
  METRICS,
  metricValue,
  compareId,
  rankPlans,
  filterSessions,
  sportSummary,
};
