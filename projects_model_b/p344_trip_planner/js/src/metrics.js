"use strict";
const { scoreRoute } = require("./domain");

function renderRoute(route) {
  return `ROUTE id=${route.id} from=${route.origin} to=${route.destination} ` +
    `km=${route.distance} min=${route.duration} cost=${route.cost} ` +
    `mode=${route.mode} xfers=${route.transfers} score=${scoreRoute(route)}`;
}

function renderPlan(rank, route) {
  return `PLAN ${rank} id=${route.id} score=${scoreRoute(route)} ` +
    `min=${route.duration} cost=${route.cost} mode=${route.mode}`;
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[mid];
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function compareByIdThenScore(a, b) {
  const scoreA = scoreRoute(a);
  const scoreB = scoreRoute(b);
  if (scoreA !== scoreB) return scoreB - scoreA;
  if (a.id < b.id) return -1;
  if (a.id > b.id) return 1;
  return 0;
}

function buildReport(registry) {
  const routes = registry.values();
  if (routes.length === 0) {
    return "REPORT count=0 avg_cost=0 avg_min=0 median_min=0 max_km=0 best=NONE";
  }
  const best = routes.slice().sort(compareByIdThenScore)[0];
  const avgCost = Math.floor(registry.totalCost() / routes.length);
  const avgMin = Math.floor(registry.totalDuration() / routes.length);
  const med = median(routes.map((route) => route.duration));
  return `REPORT count=${routes.length} avg_cost=${avgCost} avg_min=${avgMin} ` +
    `median_min=${med} max_km=${registry.maxDistance()} best=${best.id}`;
}

module.exports = { renderRoute, renderPlan, median, buildReport };
