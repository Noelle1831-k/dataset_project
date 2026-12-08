"use strict";

const dom = require("./domain");
const lex = require("./lexer");

const QUERY_KEYS = ["difficulty", "status", "min", "max", "sort", "order", "top"];

function buildCriteria(fields) {
  if (fields === null) return null;
  const criteria = { difficulty: "all", status: "all", min: 0, max: 1000000,
    sort: "weighted", order: "desc", top: 20 };
  if ("difficulty" in fields) {
    const value = lex.decodeChoice(fields.difficulty, ["all", ...dom.DIFFICULTIES]);
    if (value === undefined) return null;
    criteria.difficulty = value;
  }
  if ("status" in fields) {
    const value = lex.decodeChoice(fields.status, ["all", ...dom.STATUSES]);
    if (value === undefined) return null;
    criteria.status = value;
  }
  const numeric = [["min", 0, 1000000], ["max", 0, 1000000], ["top", 1, 100]];
  for (const [key, low, high] of numeric) {
    if (key in fields) {
      const value = lex.decodeInt(fields[key], low, high);
      if (value === undefined) return null;
      criteria[key] = value;
    }
  }
  if (criteria.min > criteria.max) return null;
  if ("sort" in fields) {
    const value = lex.decodeChoice(fields.sort, ["score", "weighted", "moves", "id"]);
    if (value === undefined) return null;
    criteria.sort = value;
  }
  if ("order" in fields) {
    const value = lex.decodeChoice(fields.order, ["asc", "desc"]);
    if (value === undefined) return null;
    criteria.order = value;
  }
  return criteria;
}

function predicate(challenge, criteria) {
  if (criteria.difficulty !== "all" && challenge.difficulty !== criteria.difficulty) return false;
  if (criteria.status !== "all" && challenge.status !== criteria.status) return false;
  return challenge.score >= criteria.min && challenge.score <= criteria.max;
}

function compareText(a, b) {
  if (a === b) return 0;
  return a < b ? -1 : 1;
}

function compareChallenges(left, right, criteria) {
  const descending = criteria.order === "desc";
  if (criteria.sort === "id") {
    return compareText(left.cid, right.cid) * (descending ? -1 : 1);
  }
  const leftFirst = criteria.sort === "moves" ? left.moves :
    (criteria.sort === "score" ? left.score : dom.weightedOf(left));
  const rightFirst = criteria.sort === "moves" ? right.moves :
    (criteria.sort === "score" ? right.score : dom.weightedOf(right));
  if (leftFirst !== rightFirst) {
    return (leftFirst > rightFirst ? 1 : -1) * (descending ? -1 : 1);
  }
  if (criteria.sort === "moves") {
    const lw = dom.weightedOf(left);
    const rw = dom.weightedOf(right);
    if (lw !== rw) return lw > rw ? -1 : 1;
  } else if (left.moves !== right.moves) {
    return left.moves < right.moves ? -1 : 1;
  }
  return compareText(left.cid, right.cid);
}

function runQuery(items, criteria) {
  const rows = items.filter((item) => predicate(item, criteria));
  rows.sort((a, b) => compareChallenges(a, b, criteria));
  return rows.slice(0, criteria.top);
}

module.exports = { QUERY_KEYS, buildCriteria, predicate, compareChallenges, runQuery };
