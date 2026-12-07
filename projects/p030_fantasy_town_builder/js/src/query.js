"use strict";

const ranking = require("./ranking");
const store = require("./store");

function filterBuildings(town, typeFilter, minLevel) {
  const matches = [];
  for (const item of town.buildings) {
    if (typeFilter !== "ALL" && item.type !== typeFilter) {
      continue;
    }
    if (item.level < minLevel) {
      continue;
    }
    matches.push(item);
  }
  matches.sort((left, right) => left.id - right.id);
  return matches;
}

function queryRows(town, typeFilter, minLevel) {
  const rows = [];
  for (const item of filterBuildings(town, typeFilter, minLevel)) {
    rows.push({
      id: item.id, type: item.type, slot: item.slot, level: item.level,
      score: ranking.scoreOf(town, item),
    });
  }
  return rows;
}

function countByType(town) {
  const counts = {};
  for (const name of store.TYPE_NAMES) {
    counts[name] = 0;
  }
  for (const item of town.buildings) {
    counts[item.type] += 1;
  }
  return counts;
}

module.exports = { filterBuildings, queryRows, countByType };
