"use strict";

const { OWNERS, TERRAINS, powerOf } = require("./domain");
const { intArg, tokenArg } = require("./lexer");
const { renderBoard, renderFilter } = require("./metrics");
const { makeOk } = require("./ops");

function filterTerritories(registry, terrain, owner) {
  const hits = [];
  for (const territory of registry.all()) {
    if (terrain !== null && territory.terrain !== terrain) continue;
    if (owner !== null && territory.owner !== owner) continue;
    hits.push(territory);
  }
  return hits;
}

function rankByPower(registry) {
  return registry.all().slice().sort((a, b) => powerOf(b) - powerOf(a)
    || (a.tid < b.tid ? -1 : a.tid > b.tid ? 1 : 0));
}

function takeRange(items, start, stop) {
  if (start < 0) start = 0;
  if (stop > items.length) stop = items.length;
  if (start >= stop) return [];
  return items.slice(start, stop);
}

function handleFilter(args) {
  let terrain = null;
  let owner = null;
  if (Object.prototype.hasOwnProperty.call(args, "terrain")) {
    terrain = tokenArg(args, "terrain", Object.keys(TERRAINS));
  }
  if (Object.prototype.hasOwnProperty.call(args, "owner")) {
    owner = tokenArg(args, "owner", OWNERS);
  }
  return makeOk(renderFilter(filterTerritories(args.registry, terrain, owner)));
}

function handleLeaderboard(args) {
  const k = intArg(args, "k", 1, 12);
  return makeOk(renderBoard(k, takeRange(rankByPower(args.registry), 0, k)));
}

module.exports = {
  filterTerritories, rankByPower, takeRange, handleFilter, handleLeaderboard,
};
