"use strict";

// Reachability metric and deterministic top-k ranking.

const METRICS = ["OUT", "IN", "REACH"];

function reachableCount(store, start) {
  const visited = Object.create(null);
  visited[start] = true;
  const stack = [start];
  let count = 0;
  while (stack.length > 0) {
    const node = stack.pop();
    for (const route of store.routesFrom(node)) {
      const next = route.to;
      if (visited[next] === true) {
        continue;
      }
      visited[next] = true;
      count += 1;
      stack.push(next);
    }
  }
  return count;
}

function metricValue(store, stopId, metric) {
  if (metric === "OUT") {
    return store.outDegree(stopId);
  }
  if (metric === "IN") {
    return store.inDegree(stopId);
  }
  return reachableCount(store, stopId);
}

function rankStops(store, k, metric) {
  const rows = [];
  for (const stopId of store.stopIds()) {
    rows.push([stopId, metricValue(store, stopId, metric)]);
  }
  rows.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    return left[0] > right[0] ? 1 : 0;
  });
  const limit = k < rows.length ? k : rows.length;
  return rows.slice(0, limit);
}

function formatRank(rows) {
  if (rows.length === 0) {
    return ["NONE"];
  }
  const lines = [];
  for (const row of rows) {
    lines.push("RANK " + row[0] + " " + row[1]);
  }
  return lines;
}

module.exports = { METRICS, reachableCount, metricValue, rankStops, formatRank };
