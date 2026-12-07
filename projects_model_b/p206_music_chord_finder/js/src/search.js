"use strict";

const domain = require("./domain");
const { parseIntStrict } = require("./lexer");

const FILTER_KEYS = [
  "chord", "quality", "min_beats", "max_beats", "min_velocity",
  "max_velocity", "sort", "dir", "limit",
];
const SORT_KEYS = ["id", "chord", "beats", "velocity"];

function decodeRange(args, lowKey, highKey) {
  let low = 0;
  let high = 9999;
  if (Object.prototype.hasOwnProperty.call(args, lowKey)) {
    low = parseIntStrict(args[lowKey], 0, 9999);
    if (low === null) {
      return null;
    }
  }
  if (Object.prototype.hasOwnProperty.call(args, highKey)) {
    high = parseIntStrict(args[highKey], 0, 9999);
    if (high === null) {
      return null;
    }
  }
  return low <= high ? [low, high] : null;
}

function compareEvents(left, right, sortKey, direction) {
  const leftValue = left[sortKey];
  const rightValue = right[sortKey];
  if (leftValue !== rightValue) {
    const order = leftValue < rightValue ? -1 : 1;
    return direction === "asc" ? order : -order;
  }
  if (left.id === right.id) {
    return 0;
  }
  return left.id < right.id ? -1 : 1;
}

function selectEvents(events, args) {
  const keys = Object.keys(args);
  if (keys.some((key) => !FILTER_KEYS.includes(key))) {
    return { error: "ERR ARG" };
  }
  const sortKey = args.sort === undefined ? "id" : args.sort;
  const direction = args.dir === undefined ? "asc" : args.dir;
  if (!SORT_KEYS.includes(sortKey) || !["asc", "desc"].includes(direction)) {
    return { error: "ERR ARG" };
  }
  const limit = parseIntStrict(args.limit === undefined ? "20" : args.limit, 1, 50);
  if (limit === null) {
    return { error: "ERR ARG" };
  }
  for (const key of ["chord", "quality"]) {
    if (args[key] !== undefined && domain.validateToken(key, args[key]) === null) {
      return { error: "ERR ARG" };
    }
  }
  const beatRange = decodeRange(args, "min_beats", "max_beats");
  const velocityRange = decodeRange(args, "min_velocity", "max_velocity");
  if (beatRange === null || velocityRange === null) {
    return { error: "ERR ARG" };
  }
  const rows = events.filter((event) => (args.chord === undefined || event.chord === args.chord)
    && (args.quality === undefined || event.quality === args.quality)
    && beatRange[0] <= event.beats && event.beats <= beatRange[1]
    && velocityRange[0] <= event.velocity && event.velocity <= velocityRange[1]);
  rows.sort((left, right) => compareEvents(left, right, sortKey, direction));
  return { matched: rows.length, rows: rows.slice(0, limit) };
}

function filterEvents(events, args) {
  const selected = selectEvents(events, args);
  if (selected.error !== undefined) {
    return [selected.error];
  }
  const lines = [`FILTER matched=${selected.matched} shown=${selected.rows.length}`];
  for (const event of selected.rows) {
    lines.push(domain.renderEvent(event));
  }
  return lines;
}

module.exports = { FILTER_KEYS, SORT_KEYS, selectEvents, filterEvents };
