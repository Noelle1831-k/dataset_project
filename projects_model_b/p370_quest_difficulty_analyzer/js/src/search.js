"use strict";

const { DomainError } = require("./domain");
const SORTS = ["id", "score", "enemy"];
const ORDERS = ["asc", "desc"];

function bounded(fields, name, low, high) {
  const raw = fields[name];
  if (raw === undefined) return undefined;
  if (!/^[0-9]{1,9}$/.test(raw)) throw new DomainError("BAD_ARG", `${name} must be an integer`);
  const value = parseInt(raw, 10);
  if (value < low || value > high) throw new DomainError("RANGE", `${name} outside ${low}..${high}`);
  return value;
}

function compareIds(left, right) {
  if (left.qid() < right.qid()) return -1;
  if (left.qid() > right.qid()) return 1;
  return 0;
}

function matches(quest, fields) {
  if (fields.id !== undefined && quest.qid() !== fields.id) return false;
  const tier = bounded(fields, "tier", 1, 5);
  if (tier !== undefined && quest.values.tier !== tier) return false;
  const minimum = bounded(fields, "min", 0, 10000);
  const maximum = bounded(fields, "max", 0, 10000);
  if (minimum !== undefined && quest.score() < minimum) return false;
  if (maximum !== undefined && quest.score() > maximum) return false;
  return true;
}

function sortRows(quests, mode, order) {
  const rows = quests.slice();
  rows.sort((left, right) => {
    if (mode === "id") {
      const byId = compareIds(left, right);
      return order === "desc" ? -byId : byId;
    }
    const leftValue = mode === "enemy" ? left.values.enemy : left.score();
    const rightValue = mode === "enemy" ? right.values.enemy : right.score();
    if (leftValue !== rightValue) {
      return order === "desc" ? rightValue - leftValue : leftValue - rightValue;
    }
    return compareIds(left, right);
  });
  return rows;
}

function applyFilter(quests, fields) {
  const mode = fields.sort === undefined ? "id" : fields.sort;
  const order = fields.order === undefined ? "asc" : fields.order;
  if (!SORTS.includes(mode) || !ORDERS.includes(order)) {
    throw new DomainError("BAD_ARG", "bad sort or order");
  }
  const selected = quests.filter((quest) => matches(quest, fields));
  const sorted = sortRows(selected, mode, order);
  const top = bounded(fields, "top", 1, 100);
  return top === undefined ? sorted : sorted.slice(0, top);
}

function leaderboard(quests, k) {
  const rows = quests.slice();
  rows.sort((left, right) => {
    if (left.score() !== right.score()) return right.score() - left.score();
    return compareIds(left, right);
  });
  return rows.slice(0, k);
}

module.exports = { SORTS, ORDERS, bounded, matches, sortRows, applyFilter, leaderboard };
