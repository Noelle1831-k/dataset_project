"use strict";

const { valueOf } = require("./analytics");

function getRoute(store, rid) {
  const leg = store.need(rid);
  return ["ROUTE " + leg.id + " " + leg.name + " " + leg.mode + " " +
    leg.start + " " + leg.end + " " + (leg.end - leg.start) + " " +
    leg.dist + " " + leg.cost + " " + valueOf(leg)];
}

function selected(store, mode, maxCost) {
  const rows = [];
  for (const rid of store.sortedIds()) {
    const leg = store.get(rid);
    if (mode !== null && leg.mode !== mode) {
      continue;
    }
    if (maxCost !== null && leg.cost > maxCost) {
      continue;
    }
    rows.push(leg);
  }
  return rows;
}

function listRoutes(store, mode, maxCost) {
  const rows = selected(store, mode, maxCost);
  const lines = ["LIST " + rows.length];
  for (const leg of rows) {
    lines.push("ITEM " + leg.id + " " + leg.name + " " + leg.mode + " " +
      leg.start + " " + leg.end + " " + leg.dist + " " + leg.cost + " " +
      valueOf(leg));
  }
  lines.push("END");
  return lines;
}

module.exports = { getRoute, selected, listRoutes };
