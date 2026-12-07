"use strict";

const { powerOf } = require("./domain");
const { LexError, parseUint, expectKeys } = require("./lexer");

const RANGE_KEYS = ["min_gold", "max_gold", "min_food", "max_food",
  "min_troops", "max_troops", "min_power", "max_power"];
const SORT_KEYS = ["id", "name", "gold", "food", "troops", "power", "stability"];
const METRICS = ["gold", "food", "troops", "power", "stability"];

function valueOf(kingdom, key) {
  if (key === "id") return kingdom.kid;
  if (key === "name") return kingdom.name;
  if (key === "power") return powerOf(kingdom);
  return kingdom[key];
}

function limitOf(params) {
  const value = parseUint(params.limit || "10");
  if (value < 1 || value > 50) throw new LexError("BAD_ARG");
  return value;
}

function rangeValue(params, key) {
  return Object.hasOwn(params, key) ? parseUint(params[key]) : null;
}

function compareValues(left, right, key, order) {
  let cmp;
  if (key === "id" || key === "name") {
    cmp = left < right ? -1 : (left > right ? 1 : 0);
  } else {
    cmp = left < right ? -1 : (left > right ? 1 : 0);
  }
  if (cmp !== 0) return order === "desc" ? -cmp : cmp;
  return 0;
}

function sortRows(rows, key, order) {
  rows.sort((a, b) => {
    const primary = compareValues(valueOf(a, key), valueOf(b, key), key, order);
    if (primary !== 0) return primary;
    return a.kid < b.kid ? -1 : (a.kid > b.kid ? 1 : 0);
  });
}

function formatRow(kingdom) {
  return `ROW id=${kingdom.kid} name=${kingdom.name} gold=${kingdom.gold} ` +
    `food=${kingdom.food} troops=${kingdom.troops} pop=${kingdom.pop} ` +
    `stability=${kingdom.stability} power=${powerOf(kingdom)}`;
}

function filterRows(registry, params) {
  expectKeys(params, ["mode"], RANGE_KEYS.concat(["sort", "order", "limit"]));
  const sortKey = params.sort || "id";
  const order = params.order || "asc";
  if (!SORT_KEYS.includes(sortKey) || !["asc", "desc"].includes(order)) throw new LexError("BAD_ARG");
  const limit = limitOf(params);
  const bounds = {};
  for (const key of RANGE_KEYS) bounds[key] = rangeValue(params, key);
  const pairs = [["min_gold", "max_gold"], ["min_food", "max_food"],
    ["min_troops", "max_troops"], ["min_power", "max_power"]];
  for (const [low, high] of pairs) {
    if (bounds[low] !== null && bounds[high] !== null && bounds[low] > bounds[high]) {
      throw new LexError("BAD_ARG");
    }
  }
  const rows = registry.all().filter((k) => {
    const checks = [["min_gold", k.gold, true], ["max_gold", k.gold, false],
      ["min_food", k.food, true], ["max_food", k.food, false],
      ["min_troops", k.troops, true], ["max_troops", k.troops, false],
      ["min_power", powerOf(k), true], ["max_power", powerOf(k), false]];
    return checks.every(([key, value, lower]) => bounds[key] === null ||
      (lower ? value >= bounds[key] : value <= bounds[key]));
  });
  sortRows(rows, sortKey, order);
  return [`FILTER count=${rows.length}`].concat(rows.slice(0, limit).map(formatRow));
}

function leaderboardRows(registry, params) {
  expectKeys(params, ["mode", "metric"], ["limit"]);
  const metric = params.metric;
  if (!METRICS.includes(metric)) throw new LexError("BAD_ARG");
  const limit = limitOf(params);
  const rows = registry.all().slice();
  sortRows(rows, metric, "desc");
  return [`LEADERBOARD metric=${metric} count=${rows.length}`].concat(rows.slice(0, limit).map(formatRow));
}

function reportLines(registry, params) {
  expectKeys(params, ["mode", "id"]);
  const kid = params.id;
  const k = registry.get(kid);
  if (k === undefined) throw new LexError("NOT_FOUND");
  const counts = registry.relationCounts(kid);
  return [`REPORT id=${k.kid} name=${k.name} gold=${k.gold} food=${k.food} ` +
    `troops=${k.troops} pop=${k.pop} stability=${k.stability} power=${powerOf(k)} ` +
    `farm=${k.farm} barracks=${k.barracks} market=${k.market} wall=${k.wall} ` +
    `allies=${counts.allies} wars=${counts.wars}`];
}

module.exports = { filterRows, leaderboardRows, reportLines, formatRow };
