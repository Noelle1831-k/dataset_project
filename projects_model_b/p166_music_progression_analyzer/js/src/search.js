"use strict";

const { EngineError, parseInteger, rejectUnknown } = require("./lexer");
const { noteName, QUALITY_WEIGHTS } = require("./domain");
const { renderTrack } = require("./metrics");

const FILTER_KEYS = new Set([
  "id", "key", "mode", "quality", "min_len", "max_len", "sort", "order", "top",
]);
const SORT_KEYS = new Set(["id", "length", "tension", "complexity", "density"]);
const has = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function compareId(left, right) {
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function trackField(track, name) {
  if (name === "length") return track.length;
  if (name === "tension") return track.tension;
  if (name === "complexity") return track.complexity;
  return track.density;
}

function progressionHas(track, quality) {
  return track.chords.some((chord) => chord.quality === quality);
}

function applyFilter(registry, args) {
  rejectUnknown(args, FILTER_KEYS);
  let filterKey = null;
  if (has(args, "key")) filterKey = noteName(args.key).name;
  if (has(args, "mode") && args.mode !== "major" && args.mode !== "minor") {
    throw new EngineError("BAD_ARG");
  }
  if (has(args, "quality") && QUALITY_WEIGHTS[args.quality] === undefined) {
    throw new EngineError("BAD_ARG");
  }
  const low = parseInteger(has(args, "min_len") ? args.min_len : "1", 1, 16);
  const high = parseInteger(has(args, "max_len") ? args.max_len : "16", 1, 16);
  if (low > high) throw new EngineError("BAD_ARG");
  const sortKey = has(args, "sort") ? args.sort : "id";
  if (!SORT_KEYS.has(sortKey)) throw new EngineError("BAD_ARG");
  const order = has(args, "order") ? args.order : "asc";
  if (order !== "asc" && order !== "desc") throw new EngineError("BAD_ARG");
  const top = has(args, "top") ? parseInteger(args.top, 0, 64) : null;
  let selected = registry.values().filter((track) => {
    if (has(args, "id") && track.ident !== args.id) return false;
    if (filterKey !== null && track.key !== filterKey) return false;
    if (has(args, "mode") && track.mode !== args.mode) return false;
    if (has(args, "quality") && !progressionHas(track, args.quality)) return false;
    return track.length >= low && track.length <= high;
  });
  selected.sort((left, right) => {
    if (sortKey === "id") return order === "asc" ? compareId(left, right) : compareId(right, left);
    const leftValue = trackField(left, sortKey);
    const rightValue = trackField(right, sortKey);
    if (leftValue !== rightValue) return order === "asc" ? leftValue - rightValue : rightValue - leftValue;
    return compareId(left, right);
  });
  if (top !== null) selected = selected.slice(0, top);
  const lines = selected.map(renderTrack);
  lines.push(`RESULT count=${selected.length}`);
  return lines;
}

module.exports = { applyFilter, progressionHas, trackField };
