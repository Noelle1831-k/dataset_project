"use strict";

const { moduleDensity, moduleTotal } = require("./domain");

const SORT_KEYS = ["loc", "total", "density", "deps", "id"];
const ORDERS = ["asc", "desc"];

function primaryValue(module, key) {
  if (key === "total") return moduleTotal(module);
  if (key === "density") return moduleDensity(module);
  return module[key];
}

function compareModules(left, right, key, descending) {
  if (key === "id") {
    if (left.id === right.id) return 0;
    const order = left.id < right.id ? -1 : 1;
    return descending ? -order : order;
  }
  const a = primaryValue(left, key);
  const b = primaryValue(right, key);
  if (a !== b) {
    const order = a < b ? -1 : 1;
    return descending ? -order : order;
  }
  if (left.id === right.id) return 0;
  return left.id < right.id ? -1 : 1;
}

function matches(module, lang, minLoc, maxLoc) {
  if (lang !== "ANY" && module.lang !== lang) return false;
  return minLoc <= module.loc && module.loc <= maxLoc;
}

function rankModules(modules, sortKey, descending, limit) {
  const ordered = modules
    .slice()
    .sort((left, right) => compareModules(left, right, sortKey, descending));
  return { ordered, shown: ordered.slice(0, limit) };
}

function selectModules(modules, lang, minLoc, maxLoc, sortKey, descending, limit) {
  const found = modules.filter((module) => matches(module, lang, minLoc, maxLoc));
  return rankModules(found, sortKey, descending, limit);
}

module.exports = { SORT_KEYS, ORDERS, rankModules, selectModules };
