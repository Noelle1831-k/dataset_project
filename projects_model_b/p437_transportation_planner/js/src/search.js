"use strict";

const { efficiency } = require("./domain");
const { routeLine } = require("./metrics");

function compareNumber(left, right, descending) {
  const first = descending ? right : left;
  const second = descending ? left : right;
  if (first < second) {
    return -1;
  }
  if (first > second) {
    return 1;
  }
  return 0;
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function matches(route, values) {
  if (values.mode !== undefined && route.mode !== values.mode) {
    return false;
  }
  if (values.maxcost !== undefined && route.cost_cents > values.maxcost) {
    return false;
  }
  if (values.mindist !== undefined && route.dist_m < values.mindist) {
    return false;
  }
  if (values.minscore !== undefined && efficiency(route) < values.minscore) {
    return false;
  }
  return true;
}

function compareRoutes(left, right, mode) {
  if (mode === "id") {
    return compareText(left.rid, right.rid);
  }
  let order;
  if (mode === "dist") {
    order = [[left.dist_m, right.dist_m, true], [efficiency(left), efficiency(right), true], [left.dur_min, right.dur_min, false]];
  } else if (mode === "dur") {
    order = [[left.dur_min, right.dur_min, false], [efficiency(left), efficiency(right), true], [left.dist_m, right.dist_m, true]];
  } else if (mode === "cost") {
    order = [[left.cost_cents, right.cost_cents, false], [efficiency(left), efficiency(right), true], [left.dist_m, right.dist_m, true]];
  } else {
    order = [[efficiency(left), efficiency(right), true], [left.dist_m, right.dist_m, true], [left.dur_min, right.dur_min, false]];
  }
  for (const [a, b, descending] of order) {
    const verdict = compareNumber(a, b, descending);
    if (verdict !== 0) {
      return verdict;
    }
  }
  return compareText(left.rid, right.rid);
}

function applyFilter(registry, values) {
  const lines = [];
  const order = values.sort || "score";
  const selected = registry.ordered().filter((route) => matches(route, values));
  selected.sort((left, right) => compareRoutes(left, right, order));
  const limit = values.k === undefined ? selected.length : values.k;
  const kept = selected.slice(0, limit);
  lines.push("FILTER count=" + kept.length);
  for (const route of kept) {
    lines.push(routeLine(route));
  }
  return lines;
}

function applyRank(registry, values) {
  const lines = [];
  let pool = registry.ordered();
  if (values.mode !== undefined) {
    pool = pool.filter((route) => route.mode === values.mode);
  }
  pool.sort((left, right) => compareRoutes(left, right, "score"));
  const limit = values.k === undefined ? 5 : values.k;
  const kept = pool.slice(0, limit);
  lines.push("RANK count=" + kept.length);
  kept.forEach((route, index) => {
    lines.push("RANKED rank=" + (index + 1) + " id=" + route.rid + " mode=" + route.mode + " score=" + efficiency(route));
  });
  return lines;
}

module.exports = { matches, compareRoutes, applyFilter, applyRank };
