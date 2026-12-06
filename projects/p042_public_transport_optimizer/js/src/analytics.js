"use strict";

// Aggregate statistics formatted as one integer-only report line.

function busiestStop(store) {
  let bestId = null;
  let bestValue = 0;
  for (const stopId of store.stopIds()) {
    const value = store.outDegree(stopId);
    if (value > bestValue) {
      bestValue = value;
      bestId = stopId;
    } else if (value === bestValue && value > 0) {
      if (bestId === null || stopId < bestId) {
        bestId = stopId;
      }
    }
  }
  return bestId;
}

function isolatedCount(store) {
  let count = 0;
  for (const stopId of store.stopIds()) {
    if (store.outDegree(stopId) === 0 && store.inDegree(stopId) === 0) {
      count += 1;
    }
  }
  return count;
}

function summarize(store) {
  let totalMinutes = 0;
  let totalFare = 0;
  let totalDist = 0;
  let maxMinutes = 0;
  for (const routeId of store.routeIds()) {
    const route = store.routes[routeId];
    totalMinutes += route.minutes;
    totalFare += route.fare;
    totalDist += route.dist;
    if (route.minutes > maxMinutes) {
      maxMinutes = route.minutes;
    }
  }
  const routes = store.routeCount();
  const avgFare = routes > 0 ? Math.floor(totalFare / routes) : 0;
  const busiest = busiestStop(store);
  const busiestText = busiest === null ? "-" : busiest;
  return "STATS stops=" + store.stopCount()
    + " routes=" + routes
    + " zones=" + store.zoneCount()
    + " minutes=" + totalMinutes
    + " fare=" + totalFare
    + " dist=" + totalDist
    + " avg_fare=" + avgFare
    + " max_minutes=" + maxMinutes
    + " busiest=" + busiestText
    + " isolated=" + isolatedCount(store);
}

module.exports = { busiestStop, isolatedCount, summarize };
