"use strict";

const { requireArity, requireIdentifier } = require("./parser");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function sortForList(territories) {
  return territories.sort((left, right) => {
    const byRegion = compareText(left.region, right.region);
    if (byRegion !== 0) {
      return byRegion;
    }
    return compareText(left.id, right.id);
  });
}

function selectTerritories(store, region) {
  if (region === "ALL") {
    return sortForList(store.values());
  }
  const selected = [];
  for (const territory of store.values()) {
    if (territory.region === region) {
      selected.push(territory);
    }
  }
  return sortForList(selected);
}

function formatRow(territory) {
  return [
    "TERRITORY",
    territory.id,
    territory.region,
    territory.segment,
    territory.product,
    territory.rep,
    String(territory.quota),
    String(territory.revenue),
    String(territory.customers),
    String(territory.attainment()),
  ].join(" ");
}

function listQuery(store, args) {
  requireArity(args, 1);
  const region = requireIdentifier(args[0]);
  const selected = selectTerritories(store, region);
  const lines = [];
  for (const territory of selected) {
    lines.push(formatRow(territory));
  }
  return lines;
}

module.exports = {
  compareText,
  sortForList,
  selectTerritories,
  formatRow,
  listQuery,
};
