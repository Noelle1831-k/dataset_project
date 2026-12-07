"use strict";

const { LexError, decodeEnum, decodeInt, decodeInts, hasKey, rejectExtra } = require("./lexer");
const { KINDS, STYLES } = require("./domain");

const FILTER_KEYS = ["kind", "style", "minw", "maxw", "zone", "sort", "order", "top"];
const SORT_KEYS = ["id", "x", "y", "w", "area"];

function parseCriteria(pairs) {
  rejectExtra(pairs, FILTER_KEYS);
  const criteria = {
    kind: "",
    style: "",
    minw: 0,
    maxw: 1000,
    zone: null,
    sort: "id",
    desc: false,
    top: 0,
  };
  if (hasKey(pairs, "kind")) {
    criteria.kind = decodeEnum(pairs.kind, KINDS);
  }
  if (hasKey(pairs, "style")) {
    criteria.style = decodeEnum(pairs.style, STYLES);
  }
  if (hasKey(pairs, "minw")) {
    criteria.minw = decodeInt(pairs.minw, 0, 1000);
  }
  if (hasKey(pairs, "maxw")) {
    criteria.maxw = decodeInt(pairs.maxw, 0, 1000);
  }
  if (criteria.minw > criteria.maxw) {
    throw new LexError("BAD_ARG");
  }
  if (hasKey(pairs, "zone")) {
    const [x0, y0, x1, y1] = decodeInts(pairs.zone, 4);
    if (x0 < 0 || y0 < 0 || x1 > 1000 || y1 > 1000 || x1 < x0 || y1 < y0) {
      throw new LexError("BAD_ARG");
    }
    criteria.zone = [x0, y0, x1, y1];
  }
  if (hasKey(pairs, "sort")) {
    criteria.sort = decodeEnum(pairs.sort, SORT_KEYS);
  }
  if (hasKey(pairs, "order")) {
    criteria.desc = decodeEnum(pairs.order, ["asc", "desc"]) === "desc";
  }
  if (hasKey(pairs, "top")) {
    criteria.top = decodeInt(pairs.top, 0, 1000);
  }
  return criteria;
}

function matchesElement(element, criteria) {
  if (criteria.kind && element.kind !== criteria.kind) {
    return false;
  }
  if (criteria.style && element.style !== criteria.style) {
    return false;
  }
  if (element.w < criteria.minw || element.w > criteria.maxw) {
    return false;
  }
  const zone = criteria.zone;
  if (zone !== null) {
    if (element.x < zone[0] || element.y < zone[1]) {
      return false;
    }
    if (element.x + element.w > zone[2] || element.y + element.h > zone[3]) {
      return false;
    }
  }
  return true;
}

function sortKey(name) {
  if (name === "x") {
    return (element) => element.x;
  }
  if (name === "y") {
    return (element) => element.y;
  }
  if (name === "w") {
    return (element) => element.w;
  }
  if (name === "area") {
    return (element) => element.w * element.h;
  }
  return (element) => element.eid;
}

function orderElements(items, name, desc) {
  const primary = sortKey(name);
  return items.slice().sort((left, right) => {
    const a = primary(left);
    const b = primary(right);
    if (a !== b) {
      const result = a < b ? -1 : 1;
      return desc ? -result : result;
    }
    if (left.eid === right.eid) {
      return 0;
    }
    return left.eid < right.eid ? -1 : 1;
  });
}

function runFilter(registry, pairs) {
  const criteria = parseCriteria(pairs);
  const selected = registry.elements().filter((element) => matchesElement(element, criteria));
  const matched = selected.length;
  const ordered = orderElements(selected, criteria.sort, criteria.desc);
  const top = criteria.top;
  const shown = top === 0 || top >= matched ? ordered : ordered.slice(0, top);
  const lines = [`OK FILTER matched=${matched} shown=${shown.length}`];
  for (const element of shown) {
    lines.push(`ROW id=${element.eid} kind=${element.kind} x=${element.x} y=${element.y} ` +
      `w=${element.w} h=${element.h} style=${element.style} area=${element.w * element.h}`);
  }
  return lines;
}

module.exports = {
  parseCriteria,
  matchesElement,
  sortKey,
  orderElements,
  runFilter,
};
