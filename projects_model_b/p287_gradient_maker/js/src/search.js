"use strict";

const lexer = require("./lexer");
const { LexError } = lexer;
const { compareId } = require("./registry");

const FILTER_KEYS = ["type", "min_stops", "max_stops", "min_angle", "max_angle", "sort", "limit", "mode"];
const SORT_KEYS = ["id", "stops", "angle"];

function createQuery(fields) {
  /** Decode FILTER options into a validated query descriptor. */
  const query = {
    type: null,
    min_stops: 0,
    max_stops: 16,
    min_angle: 0,
    max_angle: 359,
    sort: "id",
    limit: 0,
    mode: "list",
  };
  if ("type" in fields) query.type = lexer.parseType(fields);
  for (const key of ["min_stops", "max_stops"]) {
    if (key in fields) query[key] = lexer.parseIntField(fields, key, 0, 16);
  }
  for (const key of ["min_angle", "max_angle"]) {
    if (key in fields) query[key] = lexer.parseIntField(fields, key, 0, 359);
  }
  if (query.min_stops > query.max_stops || query.min_angle > query.max_angle) {
    throw new LexError("BAD_RANGE");
  }
  if ("sort" in fields) {
    const raw = fields.sort.toLowerCase();
    if (!SORT_KEYS.includes(raw)) throw new LexError("BAD_ARG");
    query.sort = raw;
  }
  if ("limit" in fields) query.limit = lexer.parseIntField(fields, "limit", 1, 100);
  if ("mode" in fields) {
    const raw = fields.mode.toLowerCase();
    if (raw !== "list" && raw !== "stats") throw new LexError("BAD_ARG");
    query.mode = raw;
  }
  return query;
}

function matches(gradient, query) {
  /** Evaluate type and range predicates for a single gradient. */
  if (query.type !== null && gradient.type !== query.type) return false;
  const count = gradient.stops.length;
  if (count < query.min_stops || count > query.max_stops) return false;
  if (gradient.angle < query.min_angle || gradient.angle > query.max_angle) return false;
  return true;
}

function apply(registry, query) {
  /** Filter, order and truncate registry contents. */
  let rows = registry.all().filter((gradient) => matches(gradient, query));
  if (query.sort === "stops") {
    rows.sort((left, right) => {
      const delta = right.stops.length - left.stops.length;
      return delta !== 0 ? delta : compareId(left.gid, right.gid);
    });
  } else if (query.sort === "angle") {
    rows.sort((left, right) => (left.angle !== right.angle ? left.angle - right.angle : compareId(left.gid, right.gid)));
  } else {
    rows.sort((left, right) => compareId(left.gid, right.gid));
  }
  if (query.limit > 0) rows = rows.slice(0, query.limit);
  return rows;
}

module.exports = { FILTER_KEYS, createQuery, matches, apply };
