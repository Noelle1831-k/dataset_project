"use strict";

const { LexError, parseIntToken, parseKeyword, parseName, splitOptions } = require("./lexer");
const { overspendOf, statusOf, utilBp } = require("./domain");
const { formatRow, rankLine } = require("./metrics");

const FILTER_KEYS = ["cat", "min", "max", "status", "sort", "top"];
const LEADERBOARD_KEYS = ["top", "metric"];
const SORT_KEYS = ["name", "spent", "budget", "util", "overspend"];
const STATUS_KEYS = ["under", "exact", "over"];
const METRIC_KEYS = ["spent", "overspend", "util"];
const MAX_TOP = 100;
const DEFAULT_TOP = 5;

function metricValue(category, metric) {
  if (metric === "spent") {
    return category.spent;
  }
  if (metric === "util") {
    return utilBp(category.spent, category.budget);
  }
  return overspendOf(category.spent, category.budget);
}

function compareNames(left, right) {
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function sortCategories(items, key) {
  const copy = items.slice();
  if (key === "name") {
    copy.sort(compareNames);
    return copy;
  }
  copy.sort((left, right) => {
    const delta = metricValue(right, key) - metricValue(left, key);
    return delta !== 0 ? delta : compareNames(left, right);
  });
  return copy;
}

function select(repo, opts) {
  const minimum = opts.min === undefined ? null : parseIntToken(opts.min, 0, 1000000000000);
  const maximum = opts.max === undefined ? null : parseIntToken(opts.max, 0, 1000000000000);
  const wanted = opts.cat === undefined ? null : parseName(opts.cat);
  const status = opts.status === undefined ? null : parseKeyword(opts.status, STATUS_KEYS);
  if (minimum !== null && maximum !== null && minimum > maximum) {
    throw new LexError("RANGE");
  }
  const picked = [];
  for (const item of repo.items.values()) {
    if (wanted !== null && item.name !== wanted) {
      continue;
    }
    if (minimum !== null && item.spent < minimum) {
      continue;
    }
    if (maximum !== null && item.spent > maximum) {
      continue;
    }
    if (status !== null && statusOf(item.spent, item.budget) !== status) {
      continue;
    }
    picked.push(item);
  }
  return picked;
}

function runFilter(repo, args) {
  const opts = splitOptions(args, FILTER_KEYS);
  const key = opts.sort === undefined ? "name" : parseKeyword(opts.sort, SORT_KEYS);
  const limit = opts.top === undefined ? null : parseIntToken(opts.top, 1, MAX_TOP);
  let picked = sortCategories(select(repo, opts), key);
  if (limit !== null) {
    picked = picked.slice(0, limit);
  }
  const lines = [`RESULT count=${picked.length}`];
  for (const item of picked) {
    lines.push(formatRow(item));
  }
  return lines;
}

function runLeaderboard(repo, args) {
  const opts = splitOptions(args, LEADERBOARD_KEYS);
  const metric = opts.metric === undefined ? "overspend" : parseKeyword(opts.metric, METRIC_KEYS);
  const limit = opts.top === undefined ? DEFAULT_TOP : parseIntToken(opts.top, 1, MAX_TOP);
  const picked = sortCategories(Array.from(repo.items.values()), metric).slice(0, limit);
  const lines = [`RESULT count=${picked.length}`];
  let position = 1;
  for (const item of picked) {
    lines.push(rankLine(position, item, metricValue(item, metric)));
    position += 1;
  }
  return lines;
}

module.exports = { runFilter, runLeaderboard, sortCategories };
