"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const SORT_KEYS = ["id", "x", "y", "dir"];

function sortKey(mode) {
  if (mode === "x") {
    return (a, b) => a.x - b.x || domain.compareText(a.ident, b.ident);
  }
  if (mode === "y") {
    return (a, b) => a.y - b.y || domain.compareText(a.ident, b.ident);
  }
  if (mode === "dir") {
    return (a, b) => a.dir - b.dir || domain.compareText(a.ident, b.ident);
  }
  return (a, b) => domain.compareText(a.ident, b.ident);
}

function applySort(arrows, mode) {
  return arrows.slice().sort(sortKey(mode));
}

function filterArrows(reg, dirToken, x, y) {
  const wanted = dirToken !== null && dirToken !== "ALL" ? domain.dirIndex(dirToken) : null;
  const picked = [];
  for (const arrow of reg.sortedArrows()) {
    if (wanted !== null && arrow.dir !== wanted) {
      continue;
    }
    if (x !== null && arrow.x !== x) {
      continue;
    }
    if (y !== null && arrow.y !== y) {
      continue;
    }
    picked.push(arrow);
  }
  return picked;
}

function opQuery(reg, pairs) {
  if (!reg.state.active) {
    return { code: "NO_LEVEL", lines: [] };
  }
  if (lexer.rejectUnknown(pairs, ["dir", "x", "y", "sort", "limit"])) {
    return { code: "BAD_ARG", lines: [] };
  }
  const rawDir = lexer.lookup(pairs, "dir");
  if (rawDir !== undefined && rawDir !== "ALL" && domain.dirIndex(rawDir) === null) {
    return { code: "BAD_ARG", lines: [] };
  }
  const rawMode = lexer.lookup(pairs, "sort");
  const mode = rawMode === undefined ? "id" : rawMode;
  if (!SORT_KEYS.includes(mode)) {
    return { code: "BAD_ARG", lines: [] };
  }
  let x = null;
  let y = null;
  let limit = 64;
  for (const key of ["x", "y"]) {
    const raw = lexer.lookup(pairs, key);
    if (raw === undefined) {
      continue;
    }
    const value = lexer.decodeInt(raw);
    if (value === null) {
      return { code: "BAD_TYPE", lines: [] };
    }
    if (!reg.inBounds(value, 0)) {
      return { code: "RANGE", lines: [] };
    }
    if (key === "x") {
      x = value;
    } else {
      y = value;
    }
  }
  const rawLimit = lexer.lookup(pairs, "limit");
  if (rawLimit !== undefined) {
    limit = lexer.decodeInt(rawLimit);
    if (limit === null) {
      return { code: "BAD_TYPE", lines: [] };
    }
    if (limit < 0 || limit > 64) {
      return { code: "RANGE", lines: [] };
    }
  }
  const rows = applySort(filterArrows(reg, rawDir === undefined ? null : rawDir, x, y), mode);
  const lines = [];
  for (const arrow of rows.slice(0, limit)) {
    lines.push(`ARROW id=${arrow.ident} x=${arrow.x} y=${arrow.y} dir=${domain.dirName(arrow.dir)}`);
  }
  lines.push(`QUERY count=${rows.length} shown=${Math.min(rows.length, limit)}`);
  return { code: null, lines };
}

function opRank(reg, pairs) {
  if (!reg.state.active) {
    return { code: "NO_LEVEL", lines: [] };
  }
  if (lexer.rejectUnknown(pairs, ["k"])) {
    return { code: "BAD_ARG", lines: [] };
  }
  let k = 5;
  const rawK = lexer.lookup(pairs, "k");
  if (rawK !== undefined) {
    k = lexer.decodeInt(rawK);
    if (k === null) {
      return { code: "BAD_TYPE", lines: [] };
    }
    if (k < 1 || k > 64) {
      return { code: "RANGE", lines: [] };
    }
  }
  const ranked = [];
  for (const arrow of reg.state.arrows.values()) {
    ranked.push({
      dist: domain.manhattan(arrow.x, arrow.y, reg.state.goal[0], reg.state.goal[1]),
      ident: arrow.ident,
    });
  }
  ranked.sort((a, b) => a.dist - b.dist || domain.compareText(a.ident, b.ident));
  const lines = [];
  const shown = ranked.slice(0, k);
  for (let i = 0; i < shown.length; i += 1) {
    lines.push(`RANK i=${i + 1} id=${shown[i].ident} dist=${shown[i].dist}`);
  }
  lines.push(`RANK_TOTAL shown=${shown.length} total=${ranked.length}`);
  return { code: null, lines };
}

module.exports = { SORT_KEYS, applySort, filterArrows, opQuery, opRank };
