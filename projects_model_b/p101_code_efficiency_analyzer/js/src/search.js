"use strict";

const { CLASSES, LANGS, classify, efficiency } = require("./domain");
const { TokenError, decodeInt } = require("./lexer");

const SORTS = ["id", "eff", "time", "space"];
const METRICS = ["eff", "time", "space"];
const ORDERS = ["asc", "desc"];

function readSpec(fields) {
  const spec = { lang: null, class: null, min_eff: null, max_eff: null, sort: "id", order: "asc" };
  for (const [key, value] of Object.entries(fields)) {
    if (key === "lang") {
      const upper = value.toUpperCase();
      if (!LANGS.includes(upper)) throw new TokenError("BAD_ARG");
      spec.lang = upper;
    } else if (key === "class") {
      const upper = value.toUpperCase();
      if (!CLASSES.includes(upper)) throw new TokenError("BAD_ARG");
      spec.class = upper;
    } else if (key === "min_eff" || key === "max_eff") {
      spec[key] = decodeInt(value, 0, 10000);
    } else if (key === "sort") {
      const lower = value.toLowerCase();
      if (!SORTS.includes(lower)) throw new TokenError("BAD_ARG");
      spec.sort = lower;
    } else if (key === "order") {
      const lower = value.toLowerCase();
      if (!ORDERS.includes(lower)) throw new TokenError("BAD_ARG");
      spec.order = lower;
    } else {
      throw new TokenError("BAD_ARG");
    }
  }
  if (spec.min_eff !== null && spec.max_eff !== null && spec.min_eff > spec.max_eff) {
    throw new TokenError("BAD_ARG");
  }
  return spec;
}

function accepts(record, spec) {
  const score = efficiency(record);
  if (spec.lang !== null && record.lang !== spec.lang) return false;
  if (spec.class !== null && classify(record.time) !== spec.class) return false;
  if (spec.min_eff !== null && score < spec.min_eff) return false;
  if (spec.max_eff !== null && score > spec.max_eff) return false;
  return true;
}

function sortValue(record, key) {
  if (key === "id") return record.rid;
  if (key === "eff") return efficiency(record);
  if (key === "time") return record.time;
  return record.space;
}

function select(records, spec) {
  const kept = records.filter((record) => accepts(record, spec));
  const sign = spec.order === "desc" ? -1 : 1;
  kept.sort((left, right) => {
    const delta = sign * (sortValue(left, spec.sort) - sortValue(right, spec.sort));
    if (delta !== 0) return delta;
    return left.rid - right.rid;
  });
  return kept;
}

function leaderboard(records, metric, top) {
  const ranked = records.slice();
  ranked.sort((left, right) => {
    const primary = sortValue(right, metric) - sortValue(left, metric);
    if (primary !== 0) return primary;
    const secondary = efficiency(right) - efficiency(left);
    if (secondary !== 0) return secondary;
    if (left.time !== right.time) return left.time - right.time;
    if (left.space !== right.space) return left.space - right.space;
    return left.rid - right.rid;
  });
  return ranked.slice(0, top);
}

function readBoardArgs(fields) {
  if (!Object.prototype.hasOwnProperty.call(fields, "top")) {
    throw new TokenError("BAD_ARG");
  }
  const top = decodeInt(fields.top, 1, 1000);
  let metric = "eff";
  if (Object.prototype.hasOwnProperty.call(fields, "metric")) {
    const candidate = fields.metric.toLowerCase();
    if (!METRICS.includes(candidate)) throw new TokenError("BAD_ARG");
    metric = candidate;
  }
  for (const key of Object.keys(fields)) {
    if (key !== "top" && key !== "metric") throw new TokenError("BAD_ARG");
  }
  return { top, metric };
}

module.exports = { readSpec, accepts, sortValue, select, leaderboard, readBoardArgs };
