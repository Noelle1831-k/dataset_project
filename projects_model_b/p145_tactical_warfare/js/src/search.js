"use strict";

const { SIDES, validKind, validStatus, renderUnit } = require("./domain");
const { hasOnly } = require("./lexer");

const SORTS = ["id_asc", "hp_desc", "hp_asc", "atk_desc"];

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function unitComparator(sort) {
  if (sort === "hp_desc") {
    return function (a, b) { return b.hp - a.hp || compareText(a.id, b.id); };
  }
  if (sort === "hp_asc") {
    return function (a, b) { return a.hp - b.hp || compareText(a.id, b.id); };
  }
  if (sort === "atk_desc") {
    return function (a, b) { return b.atk - a.atk || compareText(a.id, b.id); };
  }
  return function (a, b) { return compareText(a.id, b.id); };
}

function buildUnitsReport(registry, parsed) {
  const allowed = ["mode", "side", "status", "kind", "minhp", "maxhp", "sort", "limit"];
  if (!hasOnly(parsed, allowed)) return { lines: null, error: "SYNTAX" };
  const side = parsed.value("side", "all");
  const status = parsed.value("status", "all");
  const kind = parsed.value("kind", "all");
  if ((side !== "all" && !SIDES.includes(side)) ||
      (status !== "all" && !validStatus(status)) ||
      (kind !== "all" && !validKind(kind))) {
    return { lines: null, error: "ARG" };
  }
  const minhp = parsed.integer("minhp", 0, 0, 999);
  const maxhp = parsed.integer("maxhp", 999, 0, 999);
  if (minhp.error || maxhp.error) {
    return { lines: null, error: minhp.error || maxhp.error };
  }
  if (minhp.value > maxhp.value) return { lines: null, error: "ARG" };
  const sort = parsed.value("sort", "id_asc");
  if (!SORTS.includes(sort)) return { lines: null, error: "ARG" };
  const limit = parsed.integer("limit", 100, 1, 100);
  if (limit.error) return { lines: null, error: limit.error };
  const units = Array.from(registry.units.values()).filter(function (unit) {
    return (side === "all" || unit.side === side) &&
      (status === "all" || unit.status === status) &&
      (kind === "all" || unit.kind === kind) &&
      unit.hp >= minhp.value && unit.hp <= maxhp.value;
  });
  units.sort(unitComparator(sort));
  if (units.length === 0) return { lines: ["EMPTY units"], error: null };
  return { lines: units.slice(0, limit.value).map(renderUnit), error: null };
}

function buildLeaderboard(registry, parsed) {
  if (!hasOnly(parsed, ["mode", "limit"])) return { lines: null, error: "SYNTAX" };
  const limit = parsed.integer("limit", 2, 1, 2);
  if (limit.error) return { lines: null, error: limit.error };
  const rows = SIDES.map(function (side) { return registry.scoreLine(side); });
  rows.sort(function (a, b) {
    return b.score - a.score || compareText(a.side, b.side);
  });
  return {
    lines: rows.slice(0, limit.value).map(function (row) {
      return `SIDE side=${row.side} score=${row.score} kills=${row.kills} ` +
        `damage=${row.damage} active=${row.active}`;
    }),
    error: null
  };
}

module.exports = { buildUnitsReport, buildLeaderboard };
