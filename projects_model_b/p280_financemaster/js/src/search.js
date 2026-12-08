"use strict";

const { STATUS_OK, STATUS_VOID } = require("./domain");

function matches(item, options) {
  const status = options.status || "all";
  if (status === "ok" && item.status !== STATUS_OK) {
    return false;
  }
  if (status === "void" && item.status !== STATUS_VOID) {
    return false;
  }
  if (options.kind && item.kind !== options.kind) {
    return false;
  }
  if (options.low !== null && item.amount < options.low) {
    return false;
  }
  if (options.high !== null && item.amount > options.high) {
    return false;
  }
  return true;
}

function filterActions(items, options) {
  return items.filter((item) => matches(item, options));
}

function sortActions(items, mode) {
  const copy = items.slice();
  if (mode === "top") {
    copy.sort((left, right) => (right.amount - left.amount) || (left.id - right.id));
  } else if (mode === "amount") {
    copy.sort((left, right) => (left.amount - right.amount) || (left.id - right.id));
  } else {
    copy.sort((left, right) => left.id - right.id);
  }
  return copy;
}

function runQuery(items, options, mode, limit) {
  const rows = sortActions(filterActions(items, options), mode);
  const emitted = limit > 0 && rows.length > limit ? rows.slice(0, limit) : rows;
  return { rows: emitted, count: emitted.length };
}

function topK(items, k, status) {
  return runQuery(items, { kind: "", low: null, high: null,
    status: status || "ok" }, "top", k);
}

module.exports = { matches, filterActions, sortActions, runQuery, topK };
