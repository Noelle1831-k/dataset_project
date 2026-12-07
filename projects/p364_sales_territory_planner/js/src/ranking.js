"use strict";

const { parseInteger, requireArity } = require("./parser");
const { compareText } = require("./query");

function rankKeyComparator(left, right) {
  const leftAttainment = left.attainment();
  const rightAttainment = right.attainment();
  if (leftAttainment !== rightAttainment) {
    return rightAttainment - leftAttainment;
  }
  if (left.revenue !== right.revenue) {
    return right.revenue - left.revenue;
  }
  return compareText(left.id, right.id);
}

function rankTerritories(store, limit) {
  return store.values().sort(rankKeyComparator).slice(0, limit);
}

function rankQuery(store, args) {
  requireArity(args, 1);
  const limit = parseInteger(args[0], 0, 1000);
  const selected = rankTerritories(store, limit);
  const lines = [];
  for (let index = 0; index < selected.length; index += 1) {
    const territory = selected[index];
    lines.push([
      "RANK",
      String(index + 1),
      territory.id,
      territory.rep,
      String(territory.attainment()),
      String(territory.revenue),
    ].join(" "));
  }
  return lines;
}

module.exports = { rankKeyComparator, rankTerritories, rankQuery };
