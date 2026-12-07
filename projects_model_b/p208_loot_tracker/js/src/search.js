"use strict";

const { CATEGORIES, describeItem, itemTotal, LIMITS, statusOf } = require("./domain");
const { decodeEnum, decodeInt, hasKey, protocolError, requireKeys } = require("./lexer");

const FILTER_KEYS = ["cat", "min_qty", "max_value", "status"];
const SORT_KEYS = ["value", "qty", "total"];
const STATUSES = ["ACTIVE", "EXPIRED"];

function parseFilter(pairs) {
  for (const key of Object.keys(pairs)) {
    if (FILTER_KEYS.indexOf(key) < 0) {
      throw protocolError("BAD_ARG");
    }
  }
  const predicates = {};
  if (hasKey(pairs, "cat")) {
    predicates.cat = decodeEnum(pairs.cat, CATEGORIES);
  }
  if (hasKey(pairs, "min_qty")) {
    predicates.min_qty = decodeInt(pairs.min_qty, 0, LIMITS.qtyMax);
  }
  if (hasKey(pairs, "max_value")) {
    predicates.max_value = decodeInt(pairs.max_value, 0, LIMITS.valueMax);
  }
  if (hasKey(pairs, "status")) {
    predicates.status = decodeEnum(pairs.status, STATUSES);
  }
  return predicates;
}

function matches(item, predicates, clock) {
  if (hasKey(predicates, "cat") && item.category !== predicates.cat) {
    return false;
  }
  if (hasKey(predicates, "min_qty") && item.qty < predicates.min_qty) {
    return false;
  }
  if (hasKey(predicates, "max_value") && item.value > predicates.max_value) {
    return false;
  }
  if (hasKey(predicates, "status") && statusOf(item, clock) !== predicates.status) {
    return false;
  }
  return true;
}

function selectItems(registry, predicates, clock) {
  const chosen = [];
  for (const item of registry.ordered()) {
    if (matches(item, predicates, clock)) {
      chosen.push(item);
    }
  }
  return chosen;
}

function renderFilter(chosen, clock) {
  const lines = ["OK FILTER count=" + chosen.length];
  for (const item of chosen) {
    lines.push("ITEM " + describeItem(item, clock));
  }
  return lines;
}

function scoreOf(item, sortKey) {
  if (sortKey === "qty") {
    return item.qty;
  }
  if (sortKey === "total") {
    return itemTotal(item);
  }
  return item.value;
}

function parseLeaderboard(pairs) {
  requireKeys(pairs, ["k"]);
  for (const key of Object.keys(pairs)) {
    if (key !== "k" && key !== "by") {
      throw protocolError("BAD_ARG");
    }
  }
  const rank = decodeInt(pairs.k, 1, 64);
  const sortKey = hasKey(pairs, "by") ? decodeEnum(pairs.by, SORT_KEYS) : "value";
  return { rank, sortKey };
}

function buildLeaderboard(registry, rank, sortKey) {
  const entries = registry.ordered();
  if (entries.length === 0) {
    throw protocolError("EMPTY");
  }
  const scored = entries.map((item) => ({ id: item.id, score: scoreOf(item, sortKey) }));
  scored.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  const shown = scored.slice(0, rank);
  const lines = ["OK LEADERBOARD k=" + rank + " shown=" + shown.length];
  let position = 1;
  for (const entry of shown) {
    lines.push("RANK pos=" + position + " id=" + entry.id + " score=" + entry.score);
    position += 1;
  }
  return lines;
}

module.exports = {
  FILTER_KEYS,
  SORT_KEYS,
  parseFilter,
  matches,
  selectItems,
  renderFilter,
  scoreOf,
  parseLeaderboard,
  buildLeaderboard,
};
