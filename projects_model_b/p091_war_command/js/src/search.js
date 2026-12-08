"use strict";
// Predicate filtering, deterministic multi-key sorting, and top-K listings.

const { typeValid, statusValid, renderUnit } = require("./domain");
const { parseIntStrict, requireKeys, validSector } = require("./lexer");
const { compareIds } = require("./registry");

const FILTER_KEYS = ["type", "status", "sector", "min_power", "sort", "order", "limit"];
const SORT_KEYS = ["id", "power", "upkeep"];

function valueError(args) {
  const kind = args.type;
  const status = args.status;
  const sector = args.sector;
  if (kind !== undefined && !typeValid(kind.toLowerCase())) {
    return "UNKNOWN_TYPE";
  }
  if (status !== undefined && !statusValid(status.toLowerCase())) {
    return "BAD_ARG";
  }
  if (sector !== undefined && !validSector(sector)) {
    return "BAD_ARG";
  }
  const sortKey = args.sort === undefined ? "id" : args.sort.toLowerCase();
  const order = args.order === undefined ? "asc" : args.order.toLowerCase();
  if (!SORT_KEYS.includes(sortKey) || !["asc", "desc"].includes(order)) {
    return "BAD_ARG";
  }
  return "";
}

function selectUnits(registry, parsed) {
  if (requireKeys(parsed, [], FILTER_KEYS)) {
    return { units: [], error: "SYNTAX" };
  }
  const args = parsed.args;
  const predicateError = valueError(args);
  if (predicateError) {
    return { units: [], error: predicateError };
  }
  let minimum = 0;
  if (args.min_power !== undefined) {
    const parsedMin = parseIntStrict(args.min_power, 0, 9999);
    if (parsedMin.error) {
      return { units: [], error: parsedMin.error };
    }
    minimum = parsedMin.value;
  }
  let limit = 1000;
  if (args.limit !== undefined) {
    const parsedLimit = parseIntStrict(args.limit, 1, 1000);
    if (parsedLimit.error) {
      return { units: [], error: parsedLimit.error };
    }
    limit = parsedLimit.value;
  }
  const kind = args.type === undefined ? undefined : args.type.toLowerCase();
  const status = args.status === undefined ? undefined : args.status.toLowerCase();
  const sector = args.sector;
  const units = [];
  for (const unit of registry.all()) {
    if (kind !== undefined && unit.kind !== kind) {
      continue;
    }
    if (status !== undefined && unit.status !== status) {
      continue;
    }
    if (sector !== undefined && unit.sector !== sector) {
      continue;
    }
    if (unit.power < minimum) {
      continue;
    }
    units.push(unit);
  }
  const sortKey = args.sort === undefined ? "id" : args.sort.toLowerCase();
  const descending = args.order !== undefined && args.order.toLowerCase() === "desc";
  units.sort((left, right) => compareIds(left.uid, right.uid));
  if (sortKey === "id") {
    if (descending) {
      units.reverse();
    }
  } else {
    units.sort((left, right) => {
      if (left[sortKey] !== right[sortKey]) {
        return descending ? right[sortKey] - left[sortKey] : left[sortKey] - right[sortKey];
      }
      return compareIds(left.uid, right.uid);
    });
  }
  return { units: units.slice(0, limit), error: "" };
}

function renderFront(units) {
  const lines = [];
  for (const unit of units) {
    lines.push(renderUnit(unit));
  }
  lines.push(`OK FRONT count=${units.length}`);
  return lines;
}

module.exports = { selectUnits, renderFront, FILTER_KEYS };
