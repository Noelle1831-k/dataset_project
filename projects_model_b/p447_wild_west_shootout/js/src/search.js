"use strict";

const {
  DomainError, HP_MAX, ROLES, STATUS_DOWN, STATUS_UP, WEAPONS, readInt,
  scoreOf,
} = require("./domain");

const SORT_FIELDS = ["id", "name", "hp", "bounty", "score"];
const METRIC_FIELDS = ["hp", "bounty", "accuracy", "kills", "score"];

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function sortValue(entity, field) {
  if (field === "name") return entity.name;
  if (field === "hp") return entity.hp;
  if (field === "bounty") return entity.bounty;
  if (field === "score") return scoreOf(entity);
  return entity.ident;
}

function metricValue(entity, metric) {
  if (metric === "accuracy") return entity.acc;
  if (metric === "hp") return entity.hp;
  if (metric === "bounty") return entity.bounty;
  if (metric === "kills") return entity.kills;
  return scoreOf(entity);
}

function filterEntries(entities, args) {
  const role = (args.role || "").toLowerCase();
  const weapon = (args.weapon || "").toLowerCase();
  const status = (args.status || "").toLowerCase();
  if (role && !ROLES.includes(role)) throw new DomainError("ROLE");
  if (weapon && !WEAPONS.includes(weapon)) throw new DomainError("WEAPON");
  if (status && ![STATUS_UP, STATUS_DOWN].includes(status)) {
    throw new DomainError("ARG");
  }
  const low = readInt(args, "min_hp", 0, HP_MAX, 0);
  const high = readInt(args, "max_hp", 0, HP_MAX, HP_MAX);
  if (low > high) throw new DomainError("RANGE");
  const sort = (args.sort || "id").toLowerCase();
  const order = (args.order || "asc").toLowerCase();
  if (!SORT_FIELDS.includes(sort) || !["asc", "desc"].includes(order)) {
    throw new DomainError("ARG");
  }
  const limit = readInt(args, "limit", 1, 50, 20);
  let selected = [];
  for (const entity of entities) {
    if (role && entity.role !== role) continue;
    if (weapon && entity.weapon !== weapon) continue;
    if (status && entity.status !== status) continue;
    if (entity.hp < low || entity.hp > high) continue;
    selected.push(entity);
  }
  selected.sort((left, right) => compareText(left.ident, right.ident));
  if (sort !== "id") {
    selected.sort((left, right) => {
      const first = sortValue(left, sort);
      const second = sortValue(right, sort);
      let result = 0;
      if (first < second) result = -1;
      if (first > second) result = 1;
      return order === "desc" ? -result : result;
    });
  } else if (order === "desc") {
    selected.sort((left, right) => -compareText(left.ident, right.ident));
  }
  return selected.slice(0, limit);
}

function leaderboard(entities, metric, limit) {
  if (!METRIC_FIELDS.includes(metric)) throw new DomainError("METRIC");
  return entities.slice().sort((left, right) => {
    const first = metricValue(left, metric);
    const second = metricValue(right, metric);
    if (first !== second) return second - first;
    if (scoreOf(left) !== scoreOf(right)) return scoreOf(right) - scoreOf(left);
    return compareText(left.ident, right.ident);
  }).slice(0, limit);
}

module.exports = {
  SORT_FIELDS, METRIC_FIELDS, compareText, sortValue, metricValue,
  filterEntries, leaderboard,
};
