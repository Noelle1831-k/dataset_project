"use strict";

const { computeScore } = require("./ranking");

function routeMatches(route, mode, maxScore) {
  if (mode !== "*" && route.mode !== mode) {
    return false;
  }
  return computeScore(route) <= maxScore;
}

function selectRoutes(store, mode, maxScore) {
  const chosen = [];
  for (const rid of store.ids()) {
    const route = store.get(rid);
    if (routeMatches(route, mode, maxScore)) {
      chosen.push(route);
    }
  }
  return chosen;
}

function countSelected(store, mode, maxScore) {
  return selectRoutes(store, mode, maxScore).length;
}

function formatRoute(route) {
  const parts = [
    "ROUTE", route.id, route.mode, route.origin, route.dest,
    String(route.dist), String(route.minutes), String(route.cost),
    String(route.traffic), String(computeScore(route)),
  ];
  return parts.join(" ");
}

module.exports = { routeMatches, selectRoutes, countSelected, formatRoute };
