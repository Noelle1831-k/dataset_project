"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const FILTER_KEYS = ["sport", "status", "min_goals", "max_goals", "min_score",
  "max_score", "sort", "order", "limit"];
const SORT_FIELDS = ["score", "goals", "assists", "minutes", "id", "sport"];
const TEXT_SORTS = ["id", "sport"];

function parseQuery(pairs) {
  const bad = lexer.rejectUnknownKeys(pairs, FILTER_KEYS);
  if (bad) {
    return { query: null, error: bad };
  }
  const query = { status: "all", sort: "score", order: "desc", limit: 20 };
  const status = (pairs.status || "all").toLowerCase();
  if (!["all", domain.STATUS_PENDING, domain.STATUS_RECORDED].includes(status)) {
    return { query: null, error: "BAD_ARG" };
  }
  query.status = status;
  if (Object.prototype.hasOwnProperty.call(pairs, "sport")) {
    const sport = lexer.normalizeWord(pairs.sport);
    if (!lexer.validWord(sport)) {
      return { query: null, error: "BAD_ARG" };
    }
    query.sport = sport;
  }
  const sort = (pairs.sort || "score").toLowerCase();
  if (!SORT_FIELDS.includes(sort)) {
    return { query: null, error: "BAD_ARG" };
  }
  query.sort = sort;
  const order = (pairs.order || "desc").toLowerCase();
  if (order !== "asc" && order !== "desc") {
    return { query: null, error: "BAD_ARG" };
  }
  query.order = order;
  for (const key of ["min_goals", "max_goals", "min_score", "max_score", "limit"]) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      continue;
    }
    const val = lexer.decodeInt(pairs[key]);
    if (val === null) {
      return { query: null, error: "BAD_INT" };
    }
    const ceiling = key === "limit" ? 100 : 99999;
    if (val < 0 || val > ceiling) {
      return { query: null, error: "RANGE" };
    }
    query[key] = val;
  }
  const minGoals = "min_goals" in query ? query.min_goals : 0;
  const maxGoals = "max_goals" in query ? query.max_goals : 99999;
  if (minGoals > maxGoals) {
    return { query: null, error: "RANGE" };
  }
  const minScore = "min_score" in query ? query.min_score : 0;
  const maxScore = "max_score" in query ? query.max_score : 99999;
  if (minScore > maxScore) {
    return { query: null, error: "RANGE" };
  }
  return { query, error: null };
}

function matchesQuery(match, query) {
  if (query.status !== "all" && match.status !== query.status) {
    return false;
  }
  if ("sport" in query && match.sport !== query.sport) {
    return false;
  }
  const metricKeys = ["min_goals", "max_goals", "min_score", "max_score"];
  const needsMetrics = metricKeys.some((key) => key in query);
  if (!domain.isRecorded(match)) {
    return needsMetrics ? false : true;
  }
  const goals = match.goals;
  const score = domain.performanceScore(match);
  if ("min_goals" in query && goals < query.min_goals) {
    return false;
  }
  if ("max_goals" in query && goals > query.max_goals) {
    return false;
  }
  if ("min_score" in query && score < query.min_score) {
    return false;
  }
  if ("max_score" in query && score > query.max_score) {
    return false;
  }
  return true;
}

function primary(match, field) {
  if (TEXT_SORTS.includes(field)) {
    return match[field];
  }
  if (field === "score") {
    return domain.isRecorded(match) ? domain.performanceScore(match) : -1;
  }
  return domain.fieldValue(match, field);
}

function compareMatches(left, right, field, order) {
  const a = primary(left, field);
  const b = primary(right, field);
  if (a !== b) {
    if (order === "asc") {
      return a < b ? -1 : 1;
    }
    return a > b ? -1 : 1;
  }
  const sa = domain.performanceScore(left);
  const sb = domain.performanceScore(right);
  if (sa !== sb) {
    return sa > sb ? -1 : 1;
  }
  if (left.id !== right.id) {
    return left.id < right.id ? -1 : 1;
  }
  return 0;
}

function select(reg, query) {
  let rows = reg.allMatches().filter((match) => matchesQuery(match, query));
  rows.sort((a, b) => compareMatches(a, b, query.sort, query.order));
  if (query.limit > 0) {
    rows = rows.slice(0, query.limit);
  }
  return rows;
}

function renderRow(match) {
  return "MATCH " + match.id + " sport=" + match.sport + " status=" + match.status +
    " goals=" + domain.renderMetric(match, "goals") +
    " assists=" + domain.renderMetric(match, "assists") +
    " minutes=" + domain.renderMetric(match, "minutes") +
    " score=" + domain.renderScore(match);
}

function runFilter(reg, jrn, pairs) {
  const parsed = parseQuery(pairs);
  if (parsed.error) {
    return { ok: false, lines: ["ERR " + parsed.error] };
  }
  const rows = select(reg, parsed.query);
  const lines = ["OK FILTER count=" + rows.length];
  for (const match of rows) {
    lines.push(renderRow(match));
  }
  return { ok: true, lines };
}

module.exports = {
  FILTER_KEYS, SORT_FIELDS, TEXT_SORTS,
  parseQuery, matchesQuery, compareMatches, select, renderRow, runFilter,
};
