"use strict";

const { BUILD_SPECS, MAX_LEVEL, GameError, structureOutput } = require("./domain");
const { decodeInt } = require("./lexer");
const has = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function filterStructures(items, planet, args) {
  const allowed = ["kind", "min_level", "max_level", "sort", "desc", "top"];
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new GameError("ARG", "key=" + key);
    }
  }
  const kind = has(args, "kind") ? args.kind.toLowerCase() : "";
  if (kind !== "" && !has(BUILD_SPECS, kind)) {
    throw new GameError("ARG", "key=kind");
  }
  let minLevel = 1;
  let maxLevel = MAX_LEVEL;
  if (has(args, "min_level")) {
    minLevel = decodeInt(args.min_level, 1, MAX_LEVEL);
    if (minLevel === null) {
      throw new GameError("BOUNDS", "key=min_level");
    }
  }
  if (has(args, "max_level")) {
    maxLevel = decodeInt(args.max_level, 1, MAX_LEVEL);
    if (maxLevel === null) {
      throw new GameError("BOUNDS", "key=max_level");
    }
  }
  if (minLevel > maxLevel) {
    throw new GameError("BOUNDS", "key=level_range");
  }
  const sortName = has(args, "sort") ? args.sort.toLowerCase() : "id";
  if (!["id", "level", "kind"].includes(sortName)) {
    throw new GameError("ARG", "key=sort");
  }
  let desc = 0;
  if (has(args, "desc")) {
    desc = decodeInt(args.desc, 0, 1);
    if (desc === null) {
      throw new GameError("BOUNDS", "key=desc");
    }
  }
  let top = null;
  if (has(args, "top")) {
    top = decodeInt(args.top, 0, 100);
    if (top === null) {
      throw new GameError("BOUNDS", "key=top");
    }
  }

  const chosen = [];
  for (const item of items) {
    if (kind !== "" && item.kind !== kind) {
      continue;
    }
    if (item.level < minLevel || item.level > maxLevel) {
      continue;
    }
    chosen.push(item);
  }
  chosen.sort((left, right) => {
    let compared;
    if (sortName === "level") {
      compared = (left.level - right.level) || (left.id - right.id);
    } else if (sortName === "kind") {
      compared = (left.kind < right.kind ? -1 : left.kind > right.kind ? 1 : 0) ||
                 (left.id - right.id);
    } else {
      compared = left.id - right.id;
    }
    return desc ? -compared : compared;
  });
  const limited = top === null ? chosen : chosen.slice(0, top);
  const lines = [`OK FILTER count=${limited.length}`];
  for (const item of limited) {
    lines.push(`STRUCT id=S${item.id} kind=${item.kind} level=${item.level} output=${structureOutput(item.kind, item.level, planet)}`);
  }
  return lines;
}

module.exports = { filterStructures };
