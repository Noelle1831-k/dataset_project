"use strict";

const store = require("./store");

const METRIC_FIELDS = ["score", "dist", "radius", "moons"];

function scoreOf(body) {
  return body.radius * 3 + body.moons * 50 - body.dist;
}

function metricValue(body, field) {
  if (field === "score") {
    return scoreOf(body);
  }
  if (field === "dist") {
    return body.dist;
  }
  if (field === "radius") {
    return body.radius;
  }
  return body.moons;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function topRows(state, field, limit) {
  const ordered = Array.from(state.bodies.values()).sort((left, right) => {
    const delta = metricValue(right, field) - metricValue(left, field);
    if (delta !== 0) {
      return delta;
    }
    return compareIds(left.id, right.id);
  });
  const shown = Math.min(limit, ordered.length);
  const rows = [];
  let rank = 0;
  for (const body of ordered.slice(0, shown)) {
    rank += 1;
    rows.push(rank + " " + body.id + " " + metricValue(body, field));
  }
  rows.push("END " + shown);
  return rows;
}

function routeRows(state, start, budget) {
  let current = store.find(state, start);
  const visited = [start];
  let total = 0;
  while (true) {
    let bestId = null;
    let bestHop = null;
    for (const bodyId of store.sortedIds(state)) {
      if (visited.includes(bodyId)) {
        continue;
      }
      const candidate = state.bodies.get(bodyId);
      const hop = Math.abs(candidate.dist - current.dist);
      if (bestHop === null || hop < bestHop) {
        bestId = bodyId;
        bestHop = hop;
      } else if (hop === bestHop && bodyId < bestId) {
        bestId = bodyId;
      }
    }
    if (bestId === null) {
      break;
    }
    if (total + bestHop > budget) {
      break;
    }
    total += bestHop;
    visited.push(bestId);
    current = state.bodies.get(bestId);
  }
  return [
    "ROUTE " + visited.join(" "),
    "COST " + total,
    "END " + visited.length,
  ];
}

module.exports = { METRIC_FIELDS, scoreOf, metricValue, topRows, routeRows };
