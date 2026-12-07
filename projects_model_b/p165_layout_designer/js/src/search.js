"use strict";

const { LexError, checkKeys, parseInteger } = require("./lexer");
const { KINDS, overlapArea } = require("./domain");

const SORTS = ["id", "x", "y", "area", "layer"];
const FILTER_KEYS = ["kind", "minw", "maxw", "minarea", "maxarea", "sort", "top"];

function decodeFilter(fields) {
  checkKeys(fields, [], FILTER_KEYS);
  const kind = Object.hasOwn(fields, "kind") ? fields.kind : "all";
  if (kind !== "all" && !KINDS.includes(kind)) throw new LexError("ARG");
  const bounds = {
    minw: 0,
    maxw: 9999,
    minarea: 0,
    maxarea: 99999999,
    top: null,
  };
  const ceilings = { minw: 9999, maxw: 9999, minarea: 99999999, maxarea: 99999999, top: 100000 };
  for (const key of ["minw", "maxw", "minarea", "maxarea", "top"]) {
    if (Object.hasOwn(fields, key)) bounds[key] = parseInteger(fields[key], key);
    if (bounds[key] !== null && (bounds[key] < 0 || bounds[key] > ceilings[key])) {
      throw new LexError("ARG");
    }
  }
  if (bounds.minw > bounds.maxw || bounds.minarea > bounds.maxarea) throw new LexError("ARG");
  const sort = Object.hasOwn(fields, "sort") ? fields.sort : "id";
  if (!SORTS.includes(sort)) throw new LexError("ARG");
  return { kind, bounds, sort };
}

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function keyOf(item, sort) {
  if (sort === "id") return item.eid;
  if (sort === "area") return item.w * item.h;
  return item[sort];
}

function applyFilter(elements, plan) {
  const selected = elements.filter((item) => {
    if (plan.kind !== "all" && item.kind !== plan.kind) return false;
    if (item.w < plan.bounds.minw || item.w > plan.bounds.maxw) return false;
    const area = item.w * item.h;
    if (area < plan.bounds.minarea || area > plan.bounds.maxarea) return false;
    return true;
  });
  selected.sort((left, right) => {
    const primary = compareText(keyOf(left, plan.sort), keyOf(right, plan.sort));
    return primary !== 0 ? primary : compareText(left.eid, right.eid);
  });
  return plan.bounds.top === null ? selected : selected.slice(0, plan.bounds.top);
}

function countOverlaps(elements) {
  let pairs = 0;
  for (let left = 0; left < elements.length; left += 1) {
    for (let right = left + 1; right < elements.length; right += 1) {
      if (overlapArea(elements[left], elements[right]) > 0) pairs += 1;
    }
  }
  return pairs;
}

module.exports = { decodeFilter, applyFilter, countOverlaps };
