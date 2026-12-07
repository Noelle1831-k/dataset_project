"use strict";

const { CATEGORY_WEIGHTS, threatIndex, severity, validStatus } =
  require("./domain");
const { parseBounded, splitPredicate } = require("./lexer");

function compareValue(actual, operator, expected) {
  if (operator === "=") {
    return actual === expected;
  }
  if (operator === ">") {
    return actual > expected;
  }
  if (operator === ">=") {
    return actual >= expected;
  }
  if (operator === "<") {
    return actual < expected;
  }
  return actual <= expected;
}

function buildPredicate(token) {
  const parts = splitPredicate(token);
  if (parts === null) {
    return { err: "BAD_ARG", predicate: null };
  }
  const [field, operator, raw] = parts;
  if (field === "risk") {
    const value = parseBounded(raw, 0, 1000);
    if (value === null) {
      return { err: "BAD_RISK", predicate: null };
    }
    return { err: null, predicate: { field, operator, value } };
  }
  if (field === "category") {
    if (operator !== "=") {
      return { err: "BAD_OP", predicate: null };
    }
    if (!Object.prototype.hasOwnProperty.call(CATEGORY_WEIGHTS, raw)) {
      return { err: "BAD_CATEGORY", predicate: null };
    }
    return { err: null, predicate: { field, operator, value: raw } };
  }
  if (field === "status") {
    if (operator !== "=") {
      return { err: "BAD_OP", predicate: null };
    }
    if (!validStatus(raw)) {
      return { err: "BAD_STATUS", predicate: null };
    }
    return { err: null, predicate: { field, operator, value: raw } };
  }
  return { err: "BAD_FIELD", predicate: null };
}

function matches(entity, predicate) {
  if (predicate === null) {
    return true;
  }
  if (predicate.field === "risk") {
    return compareValue(entity.risk, predicate.operator, predicate.value);
  }
  if (predicate.field === "category") {
    return entity.category === predicate.value;
  }
  return entity.status === predicate.value;
}

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function handleFilter(registry, tokens) {
  if (tokens.length > 2) {
    return { ok: false, err: "SYNTAX" };
  }
  let predicate = null;
  if (tokens.length === 2) {
    const built = buildPredicate(tokens[1]);
    if (built.err !== null) {
      return { ok: false, err: built.err };
    }
    predicate = built.predicate;
  }
  const items = registry.all().filter((entity) => matches(entity, predicate));
  items.sort((left, right) => (right.risk - left.risk) ||
    compareId(left.scanId, right.scanId));
  const lines = items.map((entity) => "REC " + entity.scanId + " " +
    entity.target + " " + entity.risk + " " + entity.status + " " +
    threatIndex(entity.risk, entity.category) + " " + severity(entity.risk));
  lines.push("TOTAL " + items.length);
  return { ok: true, lines };
}

function handleLeaderboard(registry, tokens) {
  if (tokens.length > 2) {
    return { ok: false, err: "SYNTAX" };
  }
  const limit = tokens.length === 1 ? 10 : parseBounded(tokens[1], 1, 50);
  if (limit === null) {
    return { ok: false, err: "BAD_K" };
  }
  const ranked = registry.all().map((entity) => ({
    threat: threatIndex(entity.risk, entity.category),
    risk: entity.risk,
    scanId: entity.scanId,
    severity: severity(entity.risk),
  }));
  ranked.sort((left, right) => (right.threat - left.threat) ||
    (right.risk - left.risk) || compareId(left.scanId, right.scanId));
  const shown = ranked.slice(0, limit);
  const lines = ["LEADERBOARD n=" + shown.length];
  shown.forEach((row, index) => {
    lines.push("RANK " + (index + 1) + " " + row.scanId + " " +
      row.threat + " " + row.severity);
  });
  return { ok: true, lines };
}

module.exports = { handleFilter, handleLeaderboard };
