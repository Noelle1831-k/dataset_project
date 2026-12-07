"use strict";

// Predicate compilation, stable filtering and top-K metric ranking.
const { STATUSES, score, density } = require("./domain");
const { InputError, parseDate, parseIntStrict, validName } = require("./lexer");

const FILTER_KEYS = new Set([
  "id", "dept", "owner", "status", "date_from", "date_to",
  "min_duration", "max_duration", "min_actions",
]);
const METRICS = Object.freeze(["score", "density", "attendance", "duration"]);

function compileFilters(args) {
  for (const key of Object.keys(args)) {
    if (!FILTER_KEYS.has(key)) {
      throw new InputError("ARG", "unknown-filter");
    }
  }
  const criteria = {};
  for (const key of Object.keys(args)) {
    const text = args[key];
    if (key === "id" || key === "dept" || key === "owner") {
      criteria[key] = validName(text, 32);
    } else if (key === "status") {
      if (!STATUSES.includes(text)) {
        throw new InputError("ARG", "bad-status");
      }
      criteria[key] = text;
    } else if (key === "date_from" || key === "date_to") {
      criteria[key] = parseDate(text);
    } else {
      criteria[key] = parseIntStrict(text, 0, 1600);
    }
  }
  if (criteria.date_from !== undefined && criteria.date_to !== undefined &&
      criteria.date_from > criteria.date_to) {
    throw new InputError("RANGE", "date-window");
  }
  if (criteria.min_duration !== undefined && criteria.max_duration !== undefined &&
      criteria.min_duration > criteria.max_duration) {
    throw new InputError("RANGE", "duration-window");
  }
  return criteria;
}

function matches(record, criteria) {
  if (criteria.id !== undefined && record.id !== criteria.id) {
    return false;
  }
  if (criteria.dept !== undefined && record.dept !== criteria.dept) {
    return false;
  }
  if (criteria.owner !== undefined && record.owner !== criteria.owner) {
    return false;
  }
  if (criteria.status !== undefined && record.status !== criteria.status) {
    return false;
  }
  if (criteria.date_from !== undefined && record.date < criteria.date_from) {
    return false;
  }
  if (criteria.date_to !== undefined && record.date > criteria.date_to) {
    return false;
  }
  if (criteria.min_duration !== undefined && record.duration < criteria.min_duration) {
    return false;
  }
  if (criteria.max_duration !== undefined && record.duration > criteria.max_duration) {
    return false;
  }
  if (criteria.min_actions !== undefined && record.actions < criteria.min_actions) {
    return false;
  }
  return true;
}

function compareId(left, right) {
  return left < right ? -1 : left > right ? 1 : 0;
}

function filterRecords(records, args) {
  const criteria = compileFilters(args);
  const selected = records.filter((record) => matches(record, criteria));
  return selected.sort((left, right) => (left.date - right.date) || compareId(left.id, right.id));
}

function metricValue(record, metric) {
  if (metric === "score") {
    return score(record);
  }
  if (metric === "density") {
    return density(record);
  }
  if (metric === "attendance") {
    return record.attendees;
  }
  return record.duration;
}

function leaderboard(records, args) {
  const keys = Object.keys(args);
  if (keys.some((key) => !["metric", "k", "dept"].includes(key)) ||
      args.metric === undefined || args.k === undefined) {
    throw new InputError("ARG", "leaderboard-arguments");
  }
  if (!METRICS.includes(args.metric)) {
    throw new InputError("ARG", "bad-metric");
  }
  const metric = args.metric;
  const k = parseIntStrict(args.k, 1, 20);
  const dept = args.dept === undefined ? null : validName(args.dept, 24);
  const pool = records.filter((record) => dept === null || record.dept === dept);
  const ranked = pool
    .map((record) => ({ record, value: metricValue(record, metric) }))
    .sort((left, right) => (right.value - left.value) || compareId(left.record.id, right.record.id))
    .slice(0, k);
  return { metric, count: Math.min(k, pool.length), ranked };
}

module.exports = {
  FILTER_KEYS,
  METRICS,
  compileFilters,
  matches,
  compareId,
  filterRecords,
  metricValue,
  leaderboard,
};
