"use strict";

const {
  LexError, decodeInt, decodeKind, parsePairs,
} = require("./lexer");
const { DEC_MIN, DEC_MAX, MAG_MIN, MAG_MAX, renderRow } = require("./domain");

const FILTER_KEYS = ["kind", "maglo", "maghi", "declo", "dechi", "sort", "limit"];
const SORT_KEYS = ["mag", "ra", "id", "name"];
const TOP_METRICS = ["bright", "dim", "north", "south"];
const LIMIT_MAX = 400;
const TOP_MAX = 50;

function compareKeys(left, right) {
  const span = Math.min(left.length, right.length);
  for (let i = 0; i < span; i += 1) {
    if (left[i] < right[i]) {
      return -1;
    }
    if (left[i] > right[i]) {
      return 1;
    }
  }
  return 0;
}

function filterKey(ent, mode) {
  if (mode === "id") {
    return [ent.oid];
  }
  if (mode === "name") {
    return [ent.name, ent.oid];
  }
  if (mode === "ra") {
    return [ent.ra, ent.oid];
  }
  return [ent.mag, ent.oid];
}

function rankKey(ent, metric) {
  if (metric === "bright") {
    return [ent.mag, ent.oid];
  }
  if (metric === "dim") {
    return [-ent.mag, ent.oid];
  }
  if (metric === "north") {
    return [-ent.dec, ent.oid];
  }
  return [ent.dec, ent.oid];
}

function createFilters(registry) {
  function run(tokens) {
    const pairs = parsePairs(tokens, FILTER_KEYS);
    const kind = pairs.kind === undefined ? null : decodeKind(pairs.kind);
    const maglo = pairs.maglo === undefined ? MAG_MIN : decodeInt(pairs.maglo, MAG_MIN, MAG_MAX);
    const maghi = pairs.maghi === undefined ? MAG_MAX : decodeInt(pairs.maghi, MAG_MIN, MAG_MAX);
    const declo = pairs.declo === undefined ? DEC_MIN : decodeInt(pairs.declo, DEC_MIN, DEC_MAX);
    const dechi = pairs.dechi === undefined ? DEC_MAX : decodeInt(pairs.dechi, DEC_MIN, DEC_MAX);
    const mode = pairs.sort === undefined ? "mag" : pairs.sort;
    if (SORT_KEYS.indexOf(mode) === -1) {
      throw new LexError("ARG");
    }
    const limit = pairs.limit === undefined ? LIMIT_MAX : decodeInt(pairs.limit, 1, LIMIT_MAX);
    if (maglo > maghi || declo > dechi) {
      throw new LexError("RANGE");
    }
    const hits = registry.allEntities().filter((ent) => {
      if (kind !== null && ent.kind !== kind) {
        return false;
      }
      if (ent.mag < maglo || ent.mag > maghi) {
        return false;
      }
      return ent.dec >= declo && ent.dec <= dechi;
    });
    hits.sort((left, right) => compareKeys(filterKey(left, mode), filterKey(right, mode)));
    const shown = hits.slice(0, limit);
    const lines = ["OK FILTER matched=" + hits.length + " shown=" + shown.length];
    for (const ent of shown) {
      lines.push(renderRow(ent));
    }
    lines.push("END FILTER");
    return lines;
  }
  return { run };
}

function createTops(registry) {
  function run(tokens) {
    const pairs = parsePairs(tokens, ["n", "metric"]);
    if (pairs.n === undefined || pairs.metric === undefined) {
      throw new LexError("ARG");
    }
    const count = decodeInt(pairs.n, 1, TOP_MAX);
    const metric = pairs.metric;
    if (TOP_METRICS.indexOf(metric) === -1) {
      throw new LexError("ARG");
    }
    if (registry.size() === 0) {
      throw new LexError("EMPTY");
    }
    const ranked = registry.allEntities()
      .sort((left, right) => compareKeys(rankKey(left, metric), rankKey(right, metric)));
    const shown = ranked.slice(0, count);
    const lines = ["OK TOP n=" + count + " shown=" + shown.length];
    let pos = 0;
    while (pos < shown.length) {
      lines.push("RANK pos=" + (pos + 1) + " id=" + shown[pos].oid + " mag=" + shown[pos].mag);
      pos += 1;
    }
    lines.push("END TOP");
    return lines;
  }
  return { run };
}

module.exports = {
  createFilters, createTops, compareKeys, filterKey, rankKey,
  FILTER_KEYS, SORT_KEYS, TOP_METRICS, LIMIT_MAX, TOP_MAX,
};
