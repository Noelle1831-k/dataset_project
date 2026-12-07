"use strict";
// Predicate filtering, deterministic ranking and canonical rendering.
const { KINDS, TINTS } = require("./domain");
const { LexError, ensureKeys, readEnum, readInt } = require("./lexer");

const FILTER_KEYS = ["kind", "layer", "tint", "min_area", "max_area", "min_w", "max_w", "sort", "limit"];
const SORTS = ["id", "area", "layer"];
const MAX_AREA = 100000000;

function compareId(a, b) {
  if (a < b) return -1;
  if (a > b) return 1;
  return 0;
}

function parseCriteria(pairs) {
  ensureKeys(pairs, FILTER_KEYS);
  const kind = readEnum(pairs, "kind", KINDS);
  const tint = readEnum(pairs, "tint", TINTS);
  const layer = readInt(pairs, "layer", { low: 0, high: 9 });
  const minArea = readInt(pairs, "min_area", { low: 0, high: MAX_AREA });
  const maxArea = readInt(pairs, "max_area", { low: 0, high: MAX_AREA });
  const minW = readInt(pairs, "min_w", { low: 1, high: 10000 });
  const maxW = readInt(pairs, "max_w", { low: 1, high: 10000 });
  const order = readEnum(pairs, "sort", SORTS, { defaultValue: "id" });
  const limit = readInt(pairs, "limit", { low: 1, high: 1000 });
  if (minArea !== null && maxArea !== null && minArea > maxArea) throw new LexError("RANGE");
  if (minW !== null && maxW !== null && minW > maxW) throw new LexError("RANGE");
  return { kind, tint, layer, minArea, maxArea, minW, maxW, order, limit };
}

function selectShapes(shapes, pairs) {
  const c = parseCriteria(pairs);
  const chosen = [];
  for (const shape of shapes) {
    const area = shape.area();
    if (c.kind !== null && shape.kind !== c.kind) continue;
    if (c.tint !== null && shape.tint !== c.tint) continue;
    if (c.layer !== null && shape.layer !== c.layer) continue;
    if (c.minArea !== null && area < c.minArea) continue;
    if (c.maxArea !== null && area > c.maxArea) continue;
    if (c.minW !== null && shape.w < c.minW) continue;
    if (c.maxW !== null && shape.w > c.maxW) continue;
    chosen.push(shape);
  }
  if (c.order === "id") {
    chosen.sort((a, b) => compareId(a.id, b.id));
  } else if (c.order === "area") {
    chosen.sort((a, b) => b.area() - a.area() || compareId(a.id, b.id));
  } else {
    chosen.sort((a, b) => b.layer - a.layer || compareId(a.id, b.id));
  }
  return c.limit === null ? chosen : chosen.slice(0, c.limit);
}

function renderFilter(shapes, pairs) {
  const chosen = selectShapes(shapes, pairs);
  const ids = chosen.length === 0 ? "-" : chosen.map((shape) => shape.id).join(",");
  return `OK FILTER count=${chosen.length} ids=${ids}`;
}

module.exports = { selectShapes, renderFilter };
