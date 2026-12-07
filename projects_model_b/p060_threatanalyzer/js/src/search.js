"use strict";
const { comparison, fail, parseInteger } = require("./lexer");
const domain = require("./domain");

const numeric = { severity: [1, 10], confidence: [0, 100] };
const text = { status: domain.STATUSES, source: domain.SOURCES, category: domain.CATEGORIES };
const sortKeys = ["id", "risk", "severity", "confidence"];

function compare(left, op, right) {
  if (op === "=") return left === right;
  if (op === ">=") return left >= right;
  if (op === "<=") return left <= right;
  if (op === ">") return left > right;
  return left < right;
}

function parseFilter(tokens) {
  const predicates = [];
  const options = { sort: "id", order: "asc", limit: null };
  for (const token of tokens) {
    const { key, op, value } = comparison(token);
    if (Object.prototype.hasOwnProperty.call(options, key)) {
      if (op !== "=") fail("syntax");
      if (key === "limit") options.limit = parseInteger(value, 1, 1000);
      else if (key === "order" && ["asc", "desc"].includes(value)) options.order = value;
      else if (key === "sort" && sortKeys.includes(value)) options.sort = value;
      else fail("value");
    } else if (Object.prototype.hasOwnProperty.call(numeric, key)) {
      predicates.push({ key, op, value: parseInteger(value, numeric[key][0], numeric[key][1]) });
    } else if (Object.prototype.hasOwnProperty.call(text, key) && op === "=" && text[key].includes(value)) {
      predicates.push({ key, op, value });
    } else fail("syntax");
  }
  return { predicates, options };
}

function idCompare(left, right) {
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function rankValue(threat, key) {
  if (key === "id") return threat.id;
  if (key === "risk") return domain.risk(threat);
  return threat[key];
}

function filterRows(registry, tokens) {
  const { predicates, options } = parseFilter(tokens);
  let rows = registry.all().filter((threat) => predicates.every(
    (predicate) => compare(threat[predicate.key], predicate.op, predicate.value)));
  rows.sort(idCompare);
  if (options.sort === "id") {
    rows.sort((left, right) => (options.order === "desc" ? -idCompare(left, right) : idCompare(left, right)));
  } else {
    rows.sort((left, right) => {
      const delta = rankValue(left, options.sort) - rankValue(right, options.sort);
      return options.order === "desc" ? -delta : delta;
    });
  }
  if (options.limit !== null) rows = rows.slice(0, options.limit);
  return rows;
}

function leaderboard(registry, fields) {
  const keys = Object.keys(fields);
  if (keys.length === 0 || !keys.every((key) => ["metric", "top"].includes(key))) fail("arg");
  const metric = fields.metric === undefined ? "risk" : fields.metric;
  const top = fields.top === undefined ? 5 : parseInteger(fields.top, 1, 100);
  if (!["risk", "severity", "confidence"].includes(metric)) fail("value");
  const rows = registry.all();
  rows.sort(idCompare);
  rows.sort((left, right) => rankValue(right, metric) - rankValue(left, metric));
  return { rows: rows.slice(0, top), metric };
}

module.exports = { parseFilter, compare, filterRows, leaderboard, rankValue };
