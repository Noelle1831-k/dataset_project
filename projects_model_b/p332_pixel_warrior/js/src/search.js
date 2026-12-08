"use strict";

const { parseInteger, MAX_HP_FILTER, MAX_LIMIT } = require("./lexer");

const SORTS = ["id", "hp", "name", "dmg"];
const STATUSES = ["alive", "dead", "all"];

function parseFilter(args) {
  let minHp = 0;
  if (Object.prototype.hasOwnProperty.call(args, "min_hp")) {
    minHp = parseInteger(args.min_hp, 0, MAX_HP_FILTER);
    if (minHp === null) {
      return null;
    }
  }
  const status = Object.prototype.hasOwnProperty.call(args, "status") ? args.status : "all";
  if (!STATUSES.includes(status)) {
    return null;
  }
  const sort = Object.prototype.hasOwnProperty.call(args, "sort") ? args.sort : "id";
  if (!SORTS.includes(sort)) {
    return null;
  }
  let limit = MAX_LIMIT;
  if (Object.prototype.hasOwnProperty.call(args, "limit")) {
    limit = parseInteger(args.limit, 1, MAX_LIMIT);
    if (limit === null) {
      return null;
    }
  }
  return { min_hp: minHp, status, sort, limit };
}

function matches(enemy, spec) {
  if (spec.status === "alive" && !enemy.alive) {
    return false;
  }
  if (spec.status === "dead" && enemy.alive) {
    return false;
  }
  return enemy.hp >= spec.min_hp;
}

function orderKey(sort) {
  if (sort === "hp") {
    return (enemy) => [enemy.hp, enemy.id];
  }
  if (sort === "name") {
    return (enemy) => [enemy.name, enemy.id];
  }
  if (sort === "dmg") {
    return (enemy) => [-enemy.damage, enemy.id];
  }
  return (enemy) => [enemy.id];
}

function select(registry, spec) {
  const key = orderKey(spec.sort);
  const picked = registry.list().filter((enemy) => matches(enemy, spec));
  picked.sort((left, right) => {
    const a = key(left);
    const b = key(right);
    for (let index = 0; index < a.length; index += 1) {
      if (a[index] < b[index]) {
        return -1;
      }
      if (a[index] > b[index]) {
        return 1;
      }
    }
    return 0;
  });
  return picked.slice(0, spec.limit);
}

function leaderboard(registry, top) {
  const key = orderKey("dmg");
  const ranked = registry.list();
  ranked.sort((left, right) => {
    const a = key(left);
    const b = key(right);
    return a[0] !== b[0] ? a[0] - b[0] : a[1] - b[1];
  });
  return ranked.slice(0, top);
}

module.exports = { SORTS, STATUSES, parseFilter, matches, orderKey, select, leaderboard };
