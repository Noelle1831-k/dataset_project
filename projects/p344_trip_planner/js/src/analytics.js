"use strict";

function computeStats(store) {
  const routes = store.sortedRoutes();
  const count = routes.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0];
  }
  let totalDistance = 0;
  let totalMinutes = 0;
  let totalCost = 0;
  let maxTraffic = 0;
  for (const route of routes) {
    totalDistance += route.distance;
    totalMinutes += route.minutes;
    totalCost += route.cost;
    if (route.traffic > maxTraffic) {
      maxTraffic = route.traffic;
    }
  }
  const meanMinutes = Math.floor(totalMinutes / count);
  const minutes = routes.map((route) => route.minutes);
  minutes.sort((left, right) => left - right);
  const medianIndex = Math.floor((count - 1) / 2);
  const medianMinutes = minutes[medianIndex];
  return [count, totalDistance, meanMinutes, medianMinutes,
    totalCost, maxTraffic];
}

function statsReport(store) {
  const values = computeStats(store);
  return ["STATS " + values.join(" ")];
}

module.exports = { computeStats, statsReport };
