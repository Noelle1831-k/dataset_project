"use strict";

const { MODES, efficiency } = require("./domain");

function routeLine(route) {
  return (
    "ROUTE id=" + route.rid + " mode=" + route.mode + " dist=" + route.dist_m +
    " dur=" + route.dur_min + " cost=" + route.cost_cents + " score=" + efficiency(route)
  );
}

function scoreList(routes) {
  return routes.map((route) => efficiency(route));
}

function meanScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  return Math.floor(total / scores.length);
}

function medianScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileScore(scores, pct) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((a, b) => a - b);
  const index = Math.floor(((ordered.length - 1) * pct) / 100);
  return ordered[index];
}

function reportLines(registry) {
  const routes = registry.ordered();
  const scores = scoreList(routes);
  const totals = registry.totals();
  const header =
    "REPORT count=" + routes.length + " dist=" + totals.dist + " dur=" + totals.dur +
    " cost=" + totals.cost + " mean=" + meanScore(scores) +
    " median=" + medianScore(scores) + " p90=" + percentileScore(scores, 90);
  const parts = [];
  for (const mode of MODES) {
    parts.push(mode + "=" + registry.modeTotal(mode));
  }
  return [header, "MODES " + parts.join(" ")];
}

function inspectLines(registry, rid) {
  const route = registry.get(rid);
  if (route === undefined) {
    return ["ERR NOT_FOUND"];
  }
  return [routeLine(route)];
}

module.exports = {
  routeLine,
  scoreList,
  meanScore,
  medianScore,
  percentileScore,
  reportLines,
  inspectLines,
};
