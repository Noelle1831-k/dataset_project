"use strict";

const { ProtocolError, BAD_ARG, optionalInt, textArg } = require("./lexer");
const { TERRAINS } = require("./domain");
const { compareText } = require("./registry");

const FILTER_KEYS = [
  "mode", "owner", "terrain", "min_income", "max_income", "min_troops",
  "max_troops", "sort", "dir", "limit",
];
const SORT_FIELDS = [
  "id", "owner", "terrain", "income", "troops", "defense", "fort",
  "develop", "gold",
];

function predicate(territory, filters) {
  if (filters.owner !== null && territory.owner !== filters.owner) return false;
  if (filters.terrain !== null && territory.terrain !== filters.terrain) return false;
  for (const field of ["income", "troops"]) {
    const lower = filters["min_" + field];
    const upper = filters["max_" + field];
    const value = territory[field];
    if (lower !== null && value < lower) return false;
    if (upper !== null && value > upper) return false;
  }
  return true;
}

function filterTerritories(items, args) {
  for (const key of Object.keys(args)) {
    if (FILTER_KEYS.indexOf(key) < 0) {
      throw new ProtocolError(BAD_ARG, "unknown " + key);
    }
  }
  const filters = { owner: null, terrain: null };
  if (Object.prototype.hasOwnProperty.call(args, "owner")) {
    filters.owner = textArg(args, "owner");
  }
  if (Object.prototype.hasOwnProperty.call(args, "terrain")) {
    if (!Object.prototype.hasOwnProperty.call(TERRAINS, args.terrain)) {
      throw new ProtocolError(BAD_ARG, "terrain");
    }
    filters.terrain = args.terrain;
  }
  filters.min_income = optionalInt(args, "min_income", null, 0, 10000);
  filters.max_income = optionalInt(args, "max_income", null, 0, 10000);
  filters.min_troops = optionalInt(args, "min_troops", null, 0, 1000000);
  filters.max_troops = optionalInt(args, "max_troops", null, 0, 1000000);
  const sortField = args.sort || "id";
  if (SORT_FIELDS.indexOf(sortField) < 0) {
    throw new ProtocolError(BAD_ARG, "sort");
  }
  const direction = args.dir || "asc";
  if (direction !== "asc" && direction !== "desc") {
    throw new ProtocolError(BAD_ARG, "dir");
  }
  const limit = optionalInt(args, "limit", 1000, 0, 1000);
  const attr = sortField === "id" ? "tid" : sortField;
  const rows = items.filter((territory) => predicate(territory, filters));
  rows.sort((left, right) => {
    const leftValue = left[attr];
    const rightValue = right[attr];
    if (leftValue !== rightValue) {
      const order = leftValue < rightValue ? -1 : 1;
      return direction === "desc" ? -order : order;
    }
    return compareText(left.tid, right.tid);
  });
  return rows.slice(0, limit);
}

function leaderboard(totals, args) {
  const k = optionalInt(args, "k", 1000, 1, 1000);
  const rows = totals.map((owner) => {
    const row = Object.assign({}, owner);
    row.score = owner.income * 10 + owner.troops * 3 + owner.defense * 2
      + owner.fort * 100 + owner.develop * 150;
    return row;
  });
  rows.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.troops !== right.troops) return right.troops - left.troops;
    return compareText(left.owner, right.owner);
  });
  return rows.slice(0, k);
}

module.exports = { filterTerritories, leaderboard };
