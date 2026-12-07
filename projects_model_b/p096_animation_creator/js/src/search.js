"use strict";

const {
  LexError, EASINGS, ORDERS, SORTS, decodeEnum, decodeInt, decodeName,
  requireKeys
} = require("./lexer");
const { compareNames } = require("./registry");

const FILTER_KEYS = ["track", "easing", "frame_min", "frame_max", "value_min",
  "value_max", "sort", "order", "limit"];

function compareRows(left, right, sort) {
  if (sort === "frame") {
    return left.key.frame - right.key.frame || compareNames(left.name, right.name);
  }
  if (sort === "value") {
    return left.key.value - right.key.value || compareNames(left.name, right.name) ||
      left.key.frame - right.key.frame;
  }
  return compareNames(left.name, right.name) || left.key.frame - right.key.frame;
}

function filterLines(registry, args) {
  requireKeys(args, FILTER_KEYS, []);
  const wanted = args.track === undefined ? undefined : decodeName(args.track);
  const easing = args.easing === undefined ? undefined : decodeEnum(args.easing, EASINGS);
  const fmin = decodeInt(args.frame_min === undefined ? "0" : args.frame_min, 0, 10000);
  const fmax = decodeInt(args.frame_max === undefined ? "10000" : args.frame_max, 0, 10000);
  const vmin = decodeInt(args.value_min === undefined ? "0" : args.value_min, 0, 10000);
  const vmax = decodeInt(args.value_max === undefined ? "10000" : args.value_max, 0, 10000);
  if (fmin > fmax || vmin > vmax) {
    throw new LexError("RANGE");
  }
  const sort = decodeEnum(args.sort === undefined ? "frame" : args.sort, SORTS);
  const order = decodeEnum(args.order === undefined ? "asc" : args.order, ORDERS);
  const limit = decodeInt(args.limit === undefined ? "1000" : args.limit, 1, 10000);
  const direction = order === "asc" ? 1 : -1;
  const rows = [];
  for (const track of registry.ordered()) {
    if (wanted !== undefined && track.name !== wanted) {
      continue;
    }
    for (const key of track.keys) {
      if (easing !== undefined && key.easing !== easing) {
        continue;
      }
      if (key.frame < fmin || key.frame > fmax || key.value < vmin || key.value > vmax) {
        continue;
      }
      rows.push({ name: track.name, key });
    }
  }
  rows.sort((left, right) => direction * compareRows(left, right, sort));
  const page = rows.slice(0, limit);
  const lines = [`FILTER count=${page.length}`];
  for (const row of page) {
    lines.push(`TRACK ${row.name} FRAME ${row.key.frame} VALUE ${row.key.value} ` +
      `EASING ${row.key.easing}`);
  }
  return lines;
}

module.exports = { filterLines };
