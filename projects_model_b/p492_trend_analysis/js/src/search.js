"use strict";

const { parseIntValue, parsePairs, parseEnum } = require("./lexer");
const { CATEGORIES, validWord, score } = require("./domain");

const FILTER_KEYS = [
  "id", "category", "min_reach", "max_reach", "min_score",
  "max_score", "sentiment", "sort", "order", "limit",
];
const SORTS = new Set(["score", "reach", "sentiment", "id"]);

function decodeFilter(tokens) {
  const decoded = parsePairs(tokens, FILTER_KEYS);
  if (!decoded.ok) return decoded;
  const pairs = decoded.pairs;
  const query = { sort: "score", order: "desc", limit: 500 };
  if (Object.prototype.hasOwnProperty.call(pairs, "id")) {
    if (!validWord(pairs.id, 16, "_")) return { ok: false, code: "ARG" };
    query.id = pairs.id;
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "category")) {
    const category = parseEnum(pairs.category, CATEGORIES);
    if (!category.ok) return category;
    query.category = category.value;
  }
  for (const key of ["min_reach", "max_reach"]) {
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      const value = parseIntValue(pairs[key], 0, 1000000);
      if (!value.ok) return value;
      query[key] = value.value;
    }
  }
  for (const key of ["min_score", "max_score"]) {
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      const value = parseIntValue(pairs[key], 0, 2000000);
      if (!value.ok) return value;
      query[key] = value.value;
    }
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "sentiment")) {
    const value = parseIntValue(pairs.sentiment, -100, 100);
    if (!value.ok) return value;
    query.sentiment = value.value;
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "sort")) {
    const value = parseEnum(pairs.sort, SORTS);
    if (!value.ok) return value;
    query.sort = value.value;
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "order")) {
    const value = parseEnum(pairs.order, new Set(["asc", "desc"]));
    if (!value.ok) return value;
    query.order = value.value;
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "limit")) {
    const value = parseIntValue(pairs.limit, 1, 500);
    if (!value.ok) return value;
    query.limit = value.value;
  }
  return { ok: true, query };
}

function primary(entity, field) {
  if (field === "score") return score(entity);
  if (field === "reach") return entity.reach;
  if (field === "sentiment") return entity.sentiment;
  return entity.id;
}

function compareId(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function matches(entity, query) {
  if (query.id !== undefined && entity.id !== query.id) return false;
  if (query.category !== undefined && entity.category !== query.category) return false;
  if (query.min_reach !== undefined && entity.reach < query.min_reach) return false;
  if (query.max_reach !== undefined && entity.reach > query.max_reach) return false;
  const value = score(entity);
  if (query.min_score !== undefined && value < query.min_score) return false;
  if (query.max_score !== undefined && value > query.max_score) return false;
  if (query.sentiment !== undefined && entity.sentiment !== query.sentiment) return false;
  return true;
}

function select(items, query) {
  const found = items.filter((entity) => matches(entity, query));
  const descending = query.order === "desc";
  found.sort((left, right) => {
    const a = primary(left, query.sort);
    const b = primary(right, query.sort);
    if (a < b) return descending ? 1 : -1;
    if (a > b) return descending ? -1 : 1;
    return compareId(left.id, right.id);
  });
  return found.slice(0, query.limit);
}

function renderItems(items) {
  const lines = ["FILTER count=" + items.length];
  for (const entity of items) {
    lines.push("ITEM id=" + entity.id + " topic=" + entity.topic
      + " category=" + entity.category
      + " sentiment=" + entity.sentiment
      + " reach=" + entity.reach
      + " engagement=" + entity.engagement
      + " score=" + score(entity));
  }
  return lines;
}

function runFilter(items, tokens) {
  const decoded = decodeFilter(tokens);
  if (!decoded.ok) return ["ERR " + decoded.code];
  return renderItems(select(items, decoded.query));
}

function leaderboard(items, tokens) {
  const decoded = parsePairs(tokens, ["category", "k"]);
  if (!decoded.ok) return ["ERR " + decoded.code];
  let category;
  if (Object.prototype.hasOwnProperty.call(decoded.pairs, "category")) {
    const parsed = parseEnum(decoded.pairs.category, CATEGORIES);
    if (!parsed.ok) return ["ERR " + parsed.code];
    category = parsed.value;
  }
  let k = 5;
  if (Object.prototype.hasOwnProperty.call(decoded.pairs, "k")) {
    const parsed = parseIntValue(decoded.pairs.k, 1, 500);
    if (!parsed.ok) return ["ERR " + parsed.code];
    k = parsed.value;
  }
  const pool = items.filter((entity) => category === undefined || entity.category === category);
  pool.sort((left, right) => {
    const difference = score(right) - score(left);
    return difference !== 0 ? difference : compareId(left.id, right.id);
  });
  const lines = ["LEADERBOARD count=" + Math.min(k, pool.length)];
  pool.slice(0, k).forEach((entity, index) => {
    lines.push("RANK " + (index + 1) + " id=" + entity.id + " score=" + score(entity));
  });
  return lines;
}

module.exports = { runFilter, leaderboard };
