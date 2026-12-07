"use strict";

const L = require("./lexer");
const D = require("./domain");
const { allNinjas } = require("./registry");

const FILTER_KEYS = ["style", "status", "min_hp", "max_hp", "min_atk", "sort", "order", "top"];
const SORT_KEYS = ["id", "hp", "atk", "def", "spd", "wins", "score"];
const BOARD_METRICS = ["score", "wins", "hp"];

function metricValue(ninja, metric) {
  if (metric === "score") return D.scoreOf(ninja);
  if (metric === "wins") return ninja.wins;
  if (metric === "hp") return ninja.hp;
  if (metric === "atk") return ninja.atk;
  if (metric === "def") return ninja.dfn;
  if (metric === "spd") return ninja.spd;
  return 0;
}

function parseSpec(pairs) {
  L.requirePairs(pairs, FILTER_KEYS, []);
  const spec = {
    style: null, status: null, minHp: 0, maxHp: 9999, minAtk: 0,
    sort: "id", order: "asc", top: 0
  };
  if (pairs.style !== undefined) spec.style = L.decodeChoice(pairs.style, D.STYLES);
  if (pairs.status !== undefined) spec.status = L.decodeChoice(pairs.status, D.STATUSES);
  if (pairs.min_hp !== undefined) spec.minHp = L.decodeInt(pairs.min_hp, 0, 9999);
  if (pairs.max_hp !== undefined) spec.maxHp = L.decodeInt(pairs.max_hp, 0, 9999);
  if (pairs.min_atk !== undefined) spec.minAtk = L.decodeInt(pairs.min_atk, 0, 999);
  if (pairs.sort !== undefined) spec.sort = L.decodeChoice(pairs.sort, SORT_KEYS);
  if (pairs.order !== undefined) spec.order = L.decodeChoice(pairs.order, ["asc", "desc"]);
  if (pairs.top !== undefined) spec.top = L.decodeInt(pairs.top, 0, 64);
  if (spec.minHp > spec.maxHp) throw new L.LexError("ARG");
  return spec;
}

function matches(ninja, spec) {
  if (spec.style !== null && ninja.style !== spec.style) return false;
  if (spec.status !== null && ninja.status !== spec.status) return false;
  if (ninja.hp < spec.minHp || ninja.hp > spec.maxHp) return false;
  return ninja.atk >= spec.minAtk;
}

function compareNinjas(left, right, spec) {
  if (spec.sort === "id") {
    if (left.id < right.id) return spec.order === "desc" ? 1 : -1;
    if (left.id > right.id) return spec.order === "desc" ? -1 : 1;
    return 0;
  }
  const leftValue = metricValue(left, spec.sort);
  const rightValue = metricValue(right, spec.sort);
  if (leftValue !== rightValue) {
    return spec.order === "desc" ? rightValue - leftValue : leftValue - rightValue;
  }
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function runFilter(registry, pairs) {
  const spec = parseSpec(pairs);
  const matched = allNinjas(registry).filter(function (ninja) {
    return matches(ninja, spec);
  });
  const ordered = matched.slice().sort(function (left, right) {
    return compareNinjas(left, right, spec);
  });
  const shown = spec.top === 0 ? ordered : ordered.slice(0, spec.top);
  const lines = ["FILTER count=" + matched.length + " shown=" + shown.length];
  for (const ninja of shown) {
    lines.push("MATCH id=" + ninja.id + " hp=" + ninja.hp + " atk=" + ninja.atk +
      " def=" + ninja.dfn + " spd=" + ninja.spd + " style=" + ninja.style +
      " status=" + ninja.status + " wins=" + ninja.wins + " score=" + D.scoreOf(ninja));
  }
  return lines;
}

function runBoard(registry, pairs) {
  L.requirePairs(pairs, ["metric", "top"], []);
  const metric = pairs.metric === undefined ? "score" : L.decodeChoice(pairs.metric, BOARD_METRICS);
  const top = pairs.top === undefined ? 3 : L.decodeInt(pairs.top, 1, 64);
  const ranked = allNinjas(registry).sort(function (left, right) {
    const leftValue = metricValue(left, metric);
    const rightValue = metricValue(right, metric);
    if (leftValue !== rightValue) return rightValue - leftValue;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  }).slice(0, top);
  const lines = ["BOARD metric=" + metric + " count=" + ranked.length];
  ranked.forEach(function (ninja, index) {
    lines.push("RANK pos=" + (index + 1) + " id=" + ninja.id +
      " value=" + metricValue(ninja, metric));
  });
  return lines;
}

module.exports = {
  FILTER_KEYS, SORT_KEYS, BOARD_METRICS, metricValue,
  parseSpec, matches, compareNinjas, runFilter, runBoard
};
