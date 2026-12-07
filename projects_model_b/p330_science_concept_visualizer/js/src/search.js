"use strict";

const {
  fail, parseInteger, parsePairs, parseRange,
} = require("./lexer");
const {
  FIELD_SET, SORTS, normalizeId,
} = require("./domain");

const FILTER_KEYS = new Set([
  "id", "field", "mindepth", "maxdepth", "mindifficulty", "maxdifficulty",
  "sort", "limit",
]);

function buildCriteria(tokens) {
  const pairs = parsePairs(tokens, FILTER_KEYS);
  const criteria = {
    id: null, field: null, minDepth: 1, maxDepth: 8,
    minDifficulty: 1, maxDifficulty: 100, sort: "score", limit: 20,
  };
  if (Object.prototype.hasOwnProperty.call(pairs, "id")) {
    criteria.id = normalizeId(pairs.id);
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "field")) {
    const field = pairs.field.toUpperCase();
    if (!FIELD_SET.has(field)) fail("FIELD");
    criteria.field = field;
  }
  const bounds = [
    ["mindepth", "minDepth", 0, 8],
    ["maxdepth", "maxDepth", 0, 8],
    ["mindifficulty", "minDifficulty", 0, 100],
    ["maxdifficulty", "maxDifficulty", 0, 100],
  ];
  for (const [key, field, lower, upper] of bounds) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) continue;
    const value = parseRange(pairs[key], lower, upper);
    if (value === null) fail("BAD_ARG");
    criteria[field] = value;
  }
  if (criteria.minDepth > criteria.maxDepth) fail("RANGE");
  if (criteria.minDifficulty > criteria.maxDifficulty) fail("RANGE");
  if (Object.prototype.hasOwnProperty.call(pairs, "limit")) {
    const limit = parseRange(pairs.limit, 1, 100);
    if (limit === null) fail("BAD_ARG");
    criteria.limit = limit;
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "sort")) {
    const sort = pairs.sort.toLowerCase();
    if (!SORTS.includes(sort)) fail("BAD_ARG");
    criteria.sort = sort;
  }
  return criteria;
}

function compareId(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function resolveComparator(mode) {
  if (mode === "score") {
    return (left, right) => (right.score - left.score) || compareId(left.conceptId, right.conceptId);
  }
  if (mode === "id") {
    return (left, right) => compareId(left.conceptId, right.conceptId);
  }
  if (mode === "depth") {
    return (left, right) => (right.depth - left.depth) || compareId(left.conceptId, right.conceptId);
  }
  return (left, right) => (left.difficulty - right.difficulty)
    || compareId(left.conceptId, right.conceptId);
}

function matches(concept, criteria) {
  if (criteria.id !== null && concept.conceptId !== criteria.id) return false;
  if (criteria.field !== null && concept.fieldName !== criteria.field) return false;
  if (concept.depth < criteria.minDepth || concept.depth > criteria.maxDepth) return false;
  if (concept.difficulty < criteria.minDifficulty) return false;
  if (concept.difficulty > criteria.maxDifficulty) return false;
  return true;
}

function filterConcepts(registry, tokens) {
  const criteria = buildCriteria(tokens);
  const matched = registry.allItems().filter((item) => matches(item, criteria));
  matched.sort(resolveComparator(criteria.sort));
  return {
    total: matched.length,
    visible: matched.slice(0, criteria.limit),
    sort: criteria.sort,
  };
}

function leaderboard(registry, tokens) {
  if (tokens.length !== 2) fail("ARGS");
  const limit = parseInteger(tokens[1]);
  if (limit === null || limit < 1 || limit > 100) fail("BAD_ARG");
  const ordered = registry.allItems().sort(resolveComparator("score"));
  return ordered.slice(0, limit);
}

module.exports = {
  FILTER_KEYS, buildCriteria, resolveComparator, filterConcepts,
  leaderboard, compareId,
};
