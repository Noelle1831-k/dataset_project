"use strict";

const { KINDS, STATUSES, SORTS, ORDERS } = require("./domain");
const { CommandError, decodeInteger, decodeOptions } = require("./lexer");

function parseFilter(tokens) {
  const options = decodeOptions(tokens);
  const allowed = ["class", "status", "min", "max", "sort", "order", "limit"];
  for (const key of Object.keys(options)) {
    if (!allowed.includes(key)) throw new CommandError("BAD_FILTER");
  }
  const spec = {
    kind: null, status: null, minScore: 0, maxScore: 1000,
    sortKey: "id", order: "asc", limit: 10,
  };
  if (options.class !== undefined) {
    if (!KINDS.includes(options.class)) throw new CommandError("BAD_FILTER");
    spec.kind = options.class;
  }
  if (options.status !== undefined) {
    if (!STATUSES.includes(options.status)) throw new CommandError("BAD_FILTER");
    spec.status = options.status;
  }
  if (options.min !== undefined) spec.minScore = decodeInteger(options.min, 0, 1000, "BAD_FILTER");
  if (options.max !== undefined) spec.maxScore = decodeInteger(options.max, 0, 1000, "BAD_FILTER");
  if (spec.minScore > spec.maxScore) throw new CommandError("BAD_FILTER");
  if (options.sort !== undefined) {
    if (!SORTS.includes(options.sort)) throw new CommandError("BAD_FILTER");
    spec.sortKey = options.sort;
  }
  if (options.order !== undefined) {
    if (!ORDERS.includes(options.order)) throw new CommandError("BAD_FILTER");
    spec.order = options.order;
  }
  if (options.limit !== undefined) spec.limit = decodeInteger(options.limit, 1, 50, "BAD_FILTER");
  return spec;
}

function matches(device, spec) {
  if (spec.kind !== null && device.kind !== spec.kind) return false;
  if (spec.status !== null && device.status !== spec.status) return false;
  return device.score >= spec.minScore && device.score <= spec.maxScore;
}

function compareDevices(left, right, spec) {
  if (spec.sortKey === "id") {
    let order = left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
    return spec.order === "desc" ? -order : order;
  }
  const leftValue = spec.sortKey === "score" ? left.score : left.risk;
  const rightValue = spec.sortKey === "score" ? right.score : right.risk;
  let order = leftValue < rightValue ? -1 : leftValue > rightValue ? 1 : 0;
  if (spec.order === "desc") order = -order;
  if (order !== 0) return order;
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function handleFilter(repository, tokens) {
  const spec = parseFilter(tokens);
  const matched = repository.allDevices().filter((device) => matches(device, spec));
  matched.sort((left, right) => compareDevices(left, right, spec));
  const lines = [`OK FILTER count=${matched.length}`];
  for (const device of matched.slice(0, spec.limit)) {
    lines.push(`DEV id=${device.id} kind=${device.kind} score=${device.score} status=${device.status} risk=${device.risk} scans=${device.scans}`);
  }
  return lines;
}

module.exports = { parseFilter, matches, compareDevices, handleFilter };
