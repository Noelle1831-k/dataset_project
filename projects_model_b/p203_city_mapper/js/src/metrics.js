"use strict";
// Integer statistical rollups and canonical response formatting.
function summarize(stationCount, routes) {
  const count = routes.length;
  if (count === 0) {
    return { routes: 0, stations: stationCount, avg: 0, median: 0, p90: 0,
      fare: 0, distance: 0, emission: 0 };
  }
  const minutes = routes.map((route) => route.minutes).sort((a, b) => a - b);
  let totalMinutes = 0;
  let totalFare = 0;
  let totalDistance = 0;
  let totalEmission = 0;
  for (const route of routes) {
    totalFare += route.fare;
    totalDistance += route.distance;
    totalEmission += route.emission;
  }
  for (const value of minutes) totalMinutes += value;
  const medianIndex = Math.floor((count - 1) / 2);
  const p90Index = Math.floor((90 * count + 99) / 100) - 1;
  return {
    routes: count,
    stations: stationCount,
    avg: Math.floor(totalMinutes / count),
    median: minutes[medianIndex],
    p90: minutes[p90Index],
    fare: totalFare,
    distance: totalDistance,
    emission: totalEmission
  };
}

function formatReport(stats) {
  return "REPORT routes=" + stats.routes +
    " stations=" + stats.stations +
    " avg_min=" + stats.avg +
    " median_min=" + stats.median +
    " p90_min=" + stats.p90 +
    " total_fare=" + stats.fare +
    " total_distance=" + stats.distance +
    " emission=" + stats.emission;
}

function formatRoute(route) {
  return "ROUTE id=" + route.id + " from=" + route.from + " to=" + route.to +
    " mode=" + route.mode + " minutes=" + route.minutes +
    " traffic=" + route.traffic + " status=" + route.status +
    " fare=" + route.fare + " distance=" + route.distance +
    " emission=" + route.emission;
}

function formatFilter(routes) {
  return ["FILTER count=" + routes.length, ...routes.map(formatRoute)];
}

module.exports = { summarize, formatReport, formatRoute, formatFilter };
