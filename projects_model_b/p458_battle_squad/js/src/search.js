"use strict";

const { decodeInt, decodeRole, fail, requireKeys } = require("./lexer");
const { formatUnit } = require("./metrics");

const SORT_KEYS = ["id", "power", "stamina", "cost"];

function sortValue(unit, key) {
  if (key === "power") {
    return unit.power;
  }
  if (key === "stamina") {
    return unit.stamina;
  }
  if (key === "cost") {
    return unit.cost;
  }
  return unit.id;
}

function compareId(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function parseRosterQuery(fields) {
  requireKeys(fields, ["role", "active", "min_power", "max_power", "sort", "order", "limit"]);
  const query = {
    role: null,
    active: null,
    minPower: 0,
    maxPower: 999,
    sort: "id",
    order: "asc",
    limit: 100,
  };
  if (Object.prototype.hasOwnProperty.call(fields, "role")) {
    query.role = decodeRole(fields);
  }
  if (Object.prototype.hasOwnProperty.call(fields, "active")) {
    query.active = decodeInt(fields, "active", 0, 1);
  }
  if (Object.prototype.hasOwnProperty.call(fields, "min_power")) {
    query.minPower = decodeInt(fields, "min_power", 0, 999);
  }
  if (Object.prototype.hasOwnProperty.call(fields, "max_power")) {
    query.maxPower = decodeInt(fields, "max_power", 0, 999);
  }
  if (query.minPower > query.maxPower) {
    fail("VALUE");
  }
  if (Object.prototype.hasOwnProperty.call(fields, "sort")) {
    const sort = fields.sort.toLowerCase();
    if (!SORT_KEYS.includes(sort)) {
      fail("VALUE");
    }
    query.sort = sort;
  }
  if (Object.prototype.hasOwnProperty.call(fields, "order")) {
    const order = fields.order.toLowerCase();
    if (order !== "asc" && order !== "desc") {
      fail("VALUE");
    }
    query.order = order;
  }
  if (Object.prototype.hasOwnProperty.call(fields, "limit")) {
    query.limit = decodeInt(fields, "limit", 1, 100);
  }
  return query;
}

function runRoster(units, fields) {
  const query = parseRosterQuery(fields);
  const selected = [];
  for (const unit of units) {
    if (query.role !== null && unit.role !== query.role) {
      continue;
    }
    if (query.active !== null && unit.active !== query.active) {
      continue;
    }
    if (unit.power < query.minPower || unit.power > query.maxPower) {
      continue;
    }
    selected.push(unit);
  }
  selected.sort(compareId);
  if (query.sort !== "id") {
    const key = query.sort;
    selected.sort((left, right) => {
      const difference = sortValue(left, key) - sortValue(right, key);
      if (difference !== 0) {
        return query.order === "desc" ? -difference : difference;
      }
      return compareId(left, right);
    });
  } else if (query.order === "desc") {
    selected.sort((left, right) => -compareId(left, right));
  }
  const top = selected.slice(0, query.limit);
  let total = 0;
  for (const unit of top) {
    total += unit.power;
  }
  const lines = ["ROSTER count=" + top.length + " total_power=" + total];
  for (const unit of top) {
    lines.push(formatUnit(unit));
  }
  return lines;
}

module.exports = { SORT_KEYS, parseRosterQuery, runRoster };
