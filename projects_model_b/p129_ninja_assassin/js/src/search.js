"use strict";

const { canonical } = require("./domain");
const { LexError, parseUint, parseZone, parseChoice, validateKeys } = require("./lexer");

const SORTS = new Set(["ID", "THREAT", "STEALTH", "BOUNTY"]);
const METRICS = new Set(["THREAT", "STEALTH", "BOUNTY"]);

function compareTargets(left, right, metric, order) {
  if (metric === "id") {
    if (left.id === right.id) return 0;
    const first = order === "asc" ? left.id < right.id : left.id > right.id;
    return first ? -1 : 1;
  }
  const delta = left[metric] - right[metric];
  if (delta !== 0) {
    const first = order === "asc" ? delta < 0 : delta > 0;
    return first ? -1 : 1;
  }
  if (left.id === right.id) return 0;
  return left.id < right.id ? -1 : 1;
}

function selectTargets(targets, zone, minimum, maximum, status) {
  return targets.filter((target) => {
    if (zone !== null && target.zone !== zone) return false;
    if (status !== null && target.status !== status) return false;
    if (minimum !== null && target.threat < minimum) return false;
    if (maximum !== null && target.threat > maximum) return false;
    return true;
  });
}

function runFilter(targets, tokens) {
  validateKeys(tokens, new Set(), new Set(["zone", "min_threat", "max_threat", "status", "sort", "order", "limit"]));
  const zone = tokens.zone === undefined ? null : parseZone(tokens.zone);
  const status = tokens.status === undefined ? null : parseChoice(tokens.status, new Set(["ACTIVE", "NEUTRALIZED", "EVADED"]));
  const minimum = tokens.min_threat === undefined ? null : parseUint(tokens.min_threat, 0, 1000);
  const maximum = tokens.max_threat === undefined ? null : parseUint(tokens.max_threat, 0, 1000);
  if (minimum !== null && maximum !== null && minimum > maximum) throw new LexError("RANGE");
  const metric = tokens.sort === undefined ? "ID" : parseChoice(tokens.sort, SORTS);
  const order = tokens.order === undefined ? "asc" : parseChoice(tokens.order, new Set(["ASC", "DESC"])).toLowerCase();
  const limit = tokens.limit === undefined ? 1000 : parseUint(tokens.limit, 1, 1000);
  const rows = selectTargets(targets, zone, minimum, maximum, status)
    .sort((left, right) => compareTargets(left, right, metric.toLowerCase(), order))
    .slice(0, limit);
  return [`FILTER count=${rows.length}`, ...rows.map(canonical)];
}

function runLeaderboard(targets, tokens) {
  validateKeys(tokens, new Set(), new Set(["metric", "k"]));
  const metric = tokens.metric === undefined ? "bounty" : parseChoice(tokens.metric, METRICS).toLowerCase();
  const k = tokens.k === undefined ? 3 : parseUint(tokens.k, 1, 20);
  const rows = [...targets].sort((left, right) => compareTargets(left, right, metric, "desc")).slice(0, k);
  return [`LEADERBOARD metric=${metric} k=${k}`,
    ...rows.map((target, index) => `RANK ${index + 1} id=${target.id} value=${target[metric]}`)];
}

module.exports = { compareTargets, selectTargets, runFilter, runLeaderboard };
