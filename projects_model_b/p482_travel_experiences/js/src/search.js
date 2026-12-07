"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const FILTER_SORTS = ["cost", "rating", "duration", "revenue", "id"];
const ORDERS = ["asc", "desc"];
const FILTER_FIELDS = ["theme", "min_cost", "max_cost", "min_duration",
  "max_duration", "sort", "order", "limit"];
const PRIMARY = {
  cost: (exp) => exp.cost,
  rating: (exp) => domain.ratingBp(exp),
  duration: (exp) => exp.duration,
  revenue: (exp) => exp.revenue,
  id: (exp) => exp.ident,
};

function parseFilter(fields) {
  // Decode FILTER options into a normalized predicate descriptor.
  const values = lexer.fieldMap(fields);
  for (const key of values.keys()) {
    if (!FILTER_FIELDS.includes(key)) {
      throw lexer.fail("EXTRA_ARG");
    }
  }
  const query = {
    theme: null,
    minCost: 0,
    maxCost: domain.COST_MAX,
    minDuration: 0,
    maxDuration: domain.DURATION_MAX,
    sort: "id",
    order: "asc",
    limit: 20,
  };
  if (values.has("theme")) {
    query.theme = lexer.parseChoice(values.get("theme"), domain.THEMES, "BAD_THEME");
  }
  if (values.has("min_cost")) {
    query.minCost = lexer.parseRange(values.get("min_cost"), 0, domain.COST_MAX);
  }
  if (values.has("max_cost")) {
    query.maxCost = lexer.parseRange(values.get("max_cost"), 0, domain.COST_MAX);
  }
  if (values.has("min_duration")) {
    query.minDuration = lexer.parseRange(values.get("min_duration"), 0, domain.DURATION_MAX);
  }
  if (values.has("max_duration")) {
    query.maxDuration = lexer.parseRange(values.get("max_duration"), 0, domain.DURATION_MAX);
  }
  if (values.has("sort")) {
    query.sort = lexer.parseChoice(values.get("sort"), FILTER_SORTS, "BAD_FIELD");
  }
  if (values.has("order")) {
    query.order = lexer.parseChoice(values.get("order"), ORDERS, "BAD_FIELD");
  }
  if (values.has("limit")) {
    query.limit = lexer.parseRange(values.get("limit"), 1, 100);
  }
  if (query.minCost > query.maxCost) {
    throw lexer.fail("RANGE");
  }
  if (query.minDuration > query.maxDuration) {
    throw lexer.fail("RANGE");
  }
  return query;
}

function matches(exp, query) {
  if (query.theme !== null && exp.theme !== query.theme) {
    return false;
  }
  if (exp.cost < query.minCost || exp.cost > query.maxCost) {
    return false;
  }
  if (exp.duration < query.minDuration || exp.duration > query.maxDuration) {
    return false;
  }
  return true;
}

function compareIdent(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function orderRows(rows, sortKey, order) {
  // Sort by the chosen metric, always breaking ties on ascending id.
  const sorted = rows.slice();
  if (sortKey === "id") {
    sorted.sort((a, b) => (order === "desc" ? compareIdent(b, a) : compareIdent(a, b)));
    return sorted;
  }
  const direction = order === "desc" ? -1 : 1;
  const primary = PRIMARY[sortKey];
  sorted.sort((a, b) => {
    const left = direction * primary(a);
    const right = direction * primary(b);
    if (left < right) {
      return -1;
    }
    if (left > right) {
      return 1;
    }
    return compareIdent(a, b);
  });
  return sorted;
}

function renderFilter(entries, fields) {
  // Apply the decoded query, truncate to the limit and format ROW lines.
  const query = parseFilter(fields);
  const hits = orderRows(entries.filter((exp) => matches(exp, query)), query.sort, query.order);
  const lines = [`RESULT count=${hits.length}`];
  for (const exp of hits.slice(0, query.limit)) {
    lines.push(`ROW id=${exp.ident} theme=${exp.theme} duration=${exp.duration} `
      + `cost=${exp.cost} rating_bp=${domain.ratingBp(exp)} slots=${exp.slots} revenue=${exp.revenue}`);
  }
  return lines;
}

function renderLeaderboard(entries, fields) {
  // Rank candidates by rating, then review volume, then ascending id.
  const values = lexer.fieldMap(fields);
  for (const key of values.keys()) {
    if (!["k", "theme"].includes(key)) {
      throw lexer.fail("EXTRA_ARG");
    }
  }
  if (!values.has("k")) {
    throw lexer.fail("BAD_FIELD");
  }
  const top = lexer.parseRange(values.get("k"), 1, 50);
  let theme = null;
  if (values.has("theme")) {
    theme = lexer.parseChoice(values.get("theme"), domain.THEMES, "BAD_THEME");
  }
  const hits = [];
  for (const exp of entries) {
    if (theme === null || exp.theme === theme) {
      hits.push(exp);
    }
  }
  if (hits.length === 0) {
    throw lexer.fail("EMPTY");
  }
  hits.sort((a, b) => {
    const left = domain.ratingBp(a);
    const right = domain.ratingBp(b);
    if (left !== right) {
      return right - left;
    }
    if (a.ratingCount !== b.ratingCount) {
      return b.ratingCount - a.ratingCount;
    }
    return compareIdent(a, b);
  });
  const lines = [];
  let position = 0;
  while (position < hits.length && position < top) {
    const exp = hits[position];
    lines.push(`RANK ${position + 1} ${exp.ident} rating_bp=${domain.ratingBp(exp)} `
      + `reviews=${exp.ratingCount}`);
    position += 1;
  }
  return lines;
}

module.exports = { parseFilter, matches, orderRows, renderFilter, renderLeaderboard };
