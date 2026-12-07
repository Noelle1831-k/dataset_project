"use strict";

// Predicate filtering, multi-key ordering and top-K selection.

const {
  CATEGORIES, STATUS_DONE, STATUS_OPEN, categoryOf, taskScore,
} = require("./domain");
const {
  ParseError, isValidId, optionalInt, requireInt, rejectUnknown,
} = require("./lexer");
const { formatTask } = require("./metrics");
const { ok } = require("./ops");

const SORT_MODES = ["id", "eff", "spent", "due"];
const STATUS_MODES = ["open", "done", "all"];
const K_MAX = 4096;

function statusMode(fields) {
  const raw = (Object.prototype.hasOwnProperty.call(fields, "status")
    ? fields.status : "all").toLowerCase();
  if (!STATUS_MODES.includes(raw)) throw new ParseError("ARG");
  return raw;
}

function sortMode(fields) {
  const raw = (Object.prototype.hasOwnProperty.call(fields, "sort")
    ? fields.sort : "id").toLowerCase();
  if (!SORT_MODES.includes(raw)) throw new ParseError("ARG");
  return raw;
}

function compareId(a, b) {
  if (a.tid < b.tid) return -1;
  if (a.tid > b.tid) return 1;
  return 0;
}

function keyFor(mode, a, b) {
  const sa = taskScore(a);
  const sb = taskScore(b);
  if (mode === "eff") {
    if (sb - sa !== 0) return sb - sa;
    if (a.spent - b.spent !== 0) return a.spent - b.spent;
    return compareId(a, b);
  }
  if (mode === "spent") {
    if (b.spent - a.spent !== 0) return b.spent - a.spent;
    return compareId(a, b);
  }
  if (mode === "due") {
    if (a.due - b.due !== 0) return a.due - b.due;
    return compareId(a, b);
  }
  return compareId(a, b);
}

function selectTasks(registry, fields) {
  rejectUnknown(fields, ["id", "cat", "status", "sort", "k"]);
  const wantId = Object.prototype.hasOwnProperty.call(fields, "id")
    ? fields.id : null;
  if (wantId !== null && !isValidId(wantId)) throw new ParseError("ARG");
  let wantCat = null;
  if (Object.prototype.hasOwnProperty.call(fields, "cat")) {
    wantCat = categoryOf(fields.cat);
    if (wantCat === null) throw new ParseError("ARG");
  }
  const mode = sortMode(fields);
  const status = statusMode(fields);
  const limit = optionalInt(fields, "k", 1, K_MAX, K_MAX);
  const matched = registry.all().filter((task) => {
    if (wantId !== null && task.tid !== wantId) return false;
    if (wantCat !== null && task.cat !== wantCat) return false;
    if (status === STATUS_OPEN && task.status !== STATUS_OPEN) return false;
    if (status === STATUS_DONE && task.status !== STATUS_DONE) return false;
    return true;
  });
  matched.sort((a, b) => keyFor(mode, a, b));
  return { matched, shown: matched.slice(0, limit) };
}

function runFilter(registry, fields) {
  const { matched, shown } = selectTasks(registry, fields);
  const lines = shown.map(formatTask);
  lines.push(`TOTAL matched=${matched.length} shown=${shown.length}`);
  return ok(lines);
}

function scanRange(registry, low, high) {
  let count = 0;
  for (const task of registry.all()) {
    if (task.est >= low && task.est <= high) count += 1;
  }
  return count;
}

function categoryCounts(registry) {
  const totals = {};
  for (const name of CATEGORIES) totals[name] = 0;
  for (const task of registry.all()) totals[task.cat] += 1;
  return totals;
}

function requireK(fields) {
  return requireInt(fields, "k", 1, K_MAX);
}

module.exports = {
  SORT_MODES, STATUS_MODES, K_MAX, selectTasks, runFilter, scanRange,
  categoryCounts, requireK,
};
