"use strict";

const { TYPES, shapeArea } = require("./domain");
const { compareId } = require("./registry");
const { parseInteger, requireKeys } = require("./lexer");

const SORTS = ["area_desc", "area_asc", "id_asc", "id_desc"];

function sortRows(rows, mode) {
  return rows.slice().sort((left, right) => {
    if (mode === "area_desc") {
      const delta = shapeArea(right) - shapeArea(left);
      return delta !== 0 ? delta : compareId(left.ident, right.ident);
    }
    if (mode === "area_asc") {
      const delta = shapeArea(left) - shapeArea(right);
      return delta !== 0 ? delta : compareId(left.ident, right.ident);
    }
    if (mode === "id_desc") {
      return compareId(right.ident, left.ident);
    }
    return compareId(left.ident, right.ident);
  });
}

function filterShapes(shapes, args) {
  const badKey = requireKeys(
    args, ["type", "min_area", "max_area", "sort", "top"], []);
  if (badKey !== null) {
    return { rows: [], error: badKey };
  }
  const kind = args.type;
  if (kind !== undefined && !TYPES.includes(kind)) {
    return { rows: [], error: "ARG" };
  }
  let lower = 0;
  let upper = null;
  if (args.min_area !== undefined) {
    lower = parseInteger(args.min_area, 0, 2000000000);
    if (lower === null) {
      return { rows: [], error: "ARG" };
    }
  }
  if (args.max_area !== undefined) {
    upper = parseInteger(args.max_area, 0, 2000000000);
    if (upper === null) {
      return { rows: [], error: "ARG" };
    }
  }
  if (upper !== null && lower > upper) {
    return { rows: [], error: "ARG" };
  }
  const mode = args.sort === undefined ? "id_asc" : args.sort;
  if (!SORTS.includes(mode)) {
    return { rows: [], error: "ARG" };
  }
  let limit = null;
  if (args.top !== undefined) {
    limit = parseInteger(args.top, 1, 100);
    if (limit === null) {
      return { rows: [], error: "ARG" };
    }
  }
  const rows = [];
  for (const shape of shapes) {
    if (kind !== undefined && shape.kind !== kind) {
      continue;
    }
    const value = shapeArea(shape);
    if (value < lower || (upper !== null && value > upper)) {
      continue;
    }
    rows.push(shape);
  }
  const ordered = sortRows(rows, mode);
  return { rows: limit === null ? ordered : ordered.slice(0, limit), error: null };
}

function leaderboard(shapes, count) {
  const ordered = sortRows(shapes, "area_desc");
  return ordered.slice(0, count);
}

module.exports = { SORTS, sortRows, filterShapes, leaderboard };
