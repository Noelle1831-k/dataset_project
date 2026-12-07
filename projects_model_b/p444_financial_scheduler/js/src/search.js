"use strict";
// Predicate filtering, canonical multi-key ordering and top-K ranking.

const domain = require("./domain");
const lexer = require("./lexer");

const FILTER_KEYS = ["kind", "cycle", "status", "min", "max", "sort", "order", "limit"];
const SORT_KEYS = ["id", "amount", "day", "name"];
const MAX_LIMIT = 256;
const MAX_TOP = 50;

function checkKeys(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) return "E_SYNTAX";
  }
  return "OK";
}

function readEnum(pairs, key, allowed, fallback) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return { code: "OK", value: fallback };
  }
  if (!allowed.includes(pairs[key])) return { code: "E_ARG", value: null };
  return { code: "OK", value: pairs[key] };
}

function parseFilter(pairs) {
  const keyCode = checkKeys(pairs, FILTER_KEYS);
  if (keyCode !== "OK") return { code: keyCode, config: null };
  const config = {
    kind: "any", cycle: "any", status: "any", min: 0, max: Number.MAX_SAFE_INTEGER,
    sort: "id", order: "asc", limit: 0,
  };
  for (const key of ["kind", "cycle", "status"]) {
    const families = { kind: domain.KINDS, cycle: domain.CYCLES, status: domain.STATUSES };
    const allowed = ["any"].concat(families[key]);
    const picked = readEnum(pairs, key, allowed, config[key]);
    if (picked.code !== "OK") return { code: picked.code, config: null };
    config[key] = picked.value;
  }
  const sortPick = readEnum(pairs, "sort", SORT_KEYS, config.sort);
  if (sortPick.code !== "OK") return { code: sortPick.code, config: null };
  config.sort = sortPick.value;
  const orderPick = readEnum(pairs, "order", ["asc", "desc"], config.order);
  if (orderPick.code !== "OK") return { code: orderPick.code, config: null };
  config.order = orderPick.value;
  for (const key of ["min", "max", "limit"]) {
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      const decoded = lexer.decodeInt(pairs[key]);
      if (decoded.code !== "OK") return { code: decoded.code, config: null };
      config[key] = decoded.value;
    }
  }
  if (config.limit < 0 || config.limit > MAX_LIMIT) return { code: "E_RANGE", config: null };
  return { code: "OK", config };
}

function matches(entry, config) {
  if (config.kind !== "any" && entry.kind !== config.kind) return false;
  if (config.cycle !== "any" && entry.cycle !== config.cycle) return false;
  if (config.status !== "any" && entry.status !== config.status) return false;
  return config.min <= entry.amount && entry.amount <= config.max;
}

function primary(entry, sortKey) {
  if (sortKey === "amount") return entry.amount;
  if (sortKey === "day") return entry.day;
  if (sortKey === "name") return entry.name;
  return entry.entryId;
}

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function compareEntries(left, right, sortKey, order) {
  const lp = primary(left, sortKey);
  const rp = primary(right, sortKey);
  let cmp = typeof lp === "number" ? lp - rp : compareText(lp, rp);
  if (cmp !== 0) return order === "desc" ? -cmp : cmp;
  if (left.day !== right.day) return left.day - right.day;
  return compareText(left.entryId, right.entryId);
}

function applyFilter(registry, pairs) {
  const parsed = parseFilter(pairs);
  if (parsed.code !== "OK") return { code: parsed.code, lines: [] };
  const config = parsed.config;
  const found = registry.entries().filter((entry) => matches(entry, config));
  found.sort((left, right) => compareEntries(left, right, config.sort, config.order));
  const shown = config.limit > 0 ? found.slice(0, config.limit) : found;
  const lines = ["COUNT " + found.length, "ROWS " + shown.length];
  for (const entry of shown) lines.push(domain.renderEntry(entry));
  return { code: "OK", lines };
}

function leaderboard(registry, pairs) {
  const keyCode = checkKeys(pairs, ["k", "kind"]);
  if (keyCode !== "OK") return { code: keyCode, lines: [] };
  if (!Object.prototype.hasOwnProperty.call(pairs, "k")) {
    return { code: "E_ARG", lines: [] };
  }
  const decoded = lexer.decodeInt(pairs.k);
  if (decoded.code !== "OK") return { code: decoded.code, lines: [] };
  if (decoded.value < 1 || decoded.value > MAX_TOP) return { code: "E_RANGE", lines: [] };
  const kindPick = readEnum(pairs, "kind", domain.KINDS, domain.KIND_EXPENSE);
  if (kindPick.code !== "OK") return { code: kindPick.code, lines: [] };
  if (registry.count() === 0) return { code: "E_EMPTY", lines: [] };
  const found = registry.entries().filter(
    (entry) => entry.status === domain.STATUS_ACTIVE && entry.kind === kindPick.value);
  found.sort((left, right) => {
    if (left.amount !== right.amount) return right.amount - left.amount;
    if (left.day !== right.day) return left.day - right.day;
    return compareText(left.entryId, right.entryId);
  });
  const ranked = found.slice(0, decoded.value);
  const lines = ["TOP " + ranked.length];
  for (let i = 0; i < ranked.length; i += 1) {
    const entry = ranked[i];
    lines.push("RANK " + (i + 1) + " id=" + entry.entryId +
      " amount=" + entry.amount + " day=" + entry.day);
  }
  return { code: "OK", lines };
}

module.exports = { FILTER_KEYS, SORT_KEYS, parseFilter, matches, compareEntries, applyFilter, leaderboard };
