"use strict";

const lexer = require("./lexer");

const SORT_KEYS = ["score", "bytes", "id"];
const ORDERS = ["asc", "desc"];
const SCORE_MIN = 0;
const SCORE_MAX = 10000;
const LIMIT_MAX = 100000;

function parseFilter(pairs) {
  lexer.requireKeys(pairs, [], ["proto", "min_score", "max_score", "sort", "order", "limit"]);
  const proto = Object.prototype.hasOwnProperty.call(pairs, "proto")
    ? lexer.validateProto(pairs.proto) : null;
  const minScore = Object.prototype.hasOwnProperty.call(pairs, "min_score")
    ? lexer.parseDecimal(pairs.min_score, SCORE_MIN, SCORE_MAX) : SCORE_MIN;
  const maxScore = Object.prototype.hasOwnProperty.call(pairs, "max_score")
    ? lexer.parseDecimal(pairs.max_score, SCORE_MIN, SCORE_MAX) : SCORE_MAX;
  const sortKey = (pairs.sort || "score").toLowerCase();
  if (!SORT_KEYS.includes(sortKey)) {
    throw new lexer.LexError("BAD_ARG");
  }
  const order = (pairs.order || "desc").toLowerCase();
  if (!ORDERS.includes(order)) {
    throw new lexer.LexError("BAD_ARG");
  }
  const limit = Object.prototype.hasOwnProperty.call(pairs, "limit")
    ? lexer.parseDecimal(pairs.limit, 0, LIMIT_MAX) : null;
  return { proto, minScore, maxScore, sortKey, order, limit };
}

function matches(flow, query) {
  if (query.proto !== null && flow.proto !== query.proto) {
    return false;
  }
  return flow.score >= query.minScore && flow.score <= query.maxScore;
}

function compareByPrimary(left, right, sortKey, order) {
  let primary = 0;
  if (sortKey === "id") {
    primary = left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  } else {
    primary = sortKey === "bytes" ? left.bytes - right.bytes : left.score - right.score;
  }
  if (order === "desc") {
    primary = -primary;
  }
  if (primary !== 0) {
    return primary;
  }
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function sortFlows(flows, sortKey, order) {
  return flows.slice().sort((left, right) => compareByPrimary(left, right, sortKey, order));
}

function applyFilter(flows, query) {
  const selected = flows.filter((flow) => matches(flow, query));
  return sortFlows(selected, query.sortKey, query.order);
}

function leaderboard(flows, limit) {
  const ranked = flows.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.bytes !== right.bytes) {
      return right.bytes - left.bytes;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return ranked.slice(0, limit);
}

module.exports = { parseFilter, matches, sortFlows, applyFilter, leaderboard };
