"use strict";

const domain = require("./domain");

const COMPARATORS = ["EQ", "NE", "LT", "LE", "GT", "GE"];
const LEADERBOARD_CAP = 20;

function compareValues(op, left, right) {
  switch (op) {
    case "EQ":
      return left === right;
    case "NE":
      return left !== right;
    case "LT":
      return left < right;
    case "LE":
      return left <= right;
    case "GT":
      return left > right;
    default:
      return left >= right;
  }
}

function matchesPredicate(record, kind, status, op, target) {
  if (kind !== "ALL" && record.kind !== kind) return false;
  if (status !== "ALL" && record.status !== status) return false;
  return compareValues(op, record.value, target);
}

function rankRecords(records) {
  return records.slice().sort((left, right) => {
    if (left.value !== right.value) return right.value - left.value;
    return left.rid - right.rid;
  });
}

function filterRecords(registry, kind, status, op, target) {
  const picked = registry.records().filter((record) =>
    matchesPredicate(record, kind, status, op, target)
  );
  return rankRecords(picked);
}

function buildLeaderboard(registry, limit, kind) {
  const cap = Math.min(limit, LEADERBOARD_CAP);
  const pool = registry.active().filter((record) => kind === "ALL" || record.kind === kind);
  const ordered = rankRecords(pool).slice(0, cap);
  return ordered.map((record, index) => ({ rank: index + 1, record }));
}

function renderFilterBlock(records) {
  const lines = ["FILTER " + records.length];
  records.forEach((record) => {
    lines.push(record.rid + " " + record.name + " " + record.kind + " " + record.value + " " + record.status);
  });
  return lines;
}

function renderLeaderboardBlock(rows) {
  const lines = ["LEADERBOARD " + rows.length];
  rows.forEach((row) => {
    lines.push(row.rank + " " + row.record.rid + " " + row.record.name + " " + row.record.value);
  });
  return lines;
}

function kindTotal(registry, kind) {
  let total = 0;
  registry.active().forEach((record) => {
    if (kind === "ALL" || record.kind === kind) total += record.value;
  });
  return total;
}

function scopeLabel(kind) {
  return kind === "ALL" ? "ALL" : kind;
}

function isKindToken(token) {
  return token === "ALL" || domain.KINDS.includes(token);
}

module.exports = {
  COMPARATORS,
  LEADERBOARD_CAP,
  compareValues,
  matchesPredicate,
  rankRecords,
  filterRecords,
  buildLeaderboard,
  renderFilterBlock,
  renderLeaderboardBlock,
  kindTotal,
  scopeLabel,
  isKindToken
};
