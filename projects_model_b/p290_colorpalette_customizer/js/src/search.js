"use strict";

const { metricValue, validateMetric } = require("./domain");
const { LexError, parseRange, validateArgs } = require("./lexer");
const { renderIds } = require("./metrics");

const FILTER_KEYS = [
  "min_sat", "max_sat", "min_light", "max_light",
  "min_contrast", "max_contrast", "min_hue", "max_hue",
];
const RANK_KEYS = ["metric", "limit"];

function bounds(args, lowerKey, upperKey, low, high) {
  // Both bounds are optional and remain inclusive.
  const lower = args[lowerKey] === undefined ? low : parseRange(args[lowerKey], low, high);
  const upper = args[upperKey] === undefined ? high : parseRange(args[upperKey], low, high);
  if (lower > upper) {
    throw new LexError("RANGE");
  }
  return [lower, upper];
}

function applyFilter(colors, rawTokens) {
  const args = validateArgs(rawTokens, FILTER_KEYS);
  const [satLow, satHigh] = bounds(args, "min_sat", "max_sat", 0, 100);
  const [lightLow, lightHigh] = bounds(args, "min_light", "max_light", 0, 100);
  const [contrastLow, contrastHigh] = bounds(args, "min_contrast", "max_contrast", 0, 100);
  const [hueLow, hueHigh] = bounds(args, "min_hue", "max_hue", 0, 359);
  const kept = [];
  for (const color of colors) {
    if (color.sat < satLow || color.sat > satHigh) continue;
    if (color.light < lightLow || color.light > lightHigh) continue;
    if (color.contrast < contrastLow || color.contrast > contrastHigh) continue;
    if (color.hue >= hueLow && color.hue <= hueHigh) {
      kept.push(color.ident);
    }
  }
  kept.sort((left, right) => (left < right ? -1 : left > right ? 1 : 0));
  return `FILTER count=${kept.length} ids=${renderIds(kept)}`;
}

function applyLeaderboard(colors, rawTokens) {
  const args = validateArgs(rawTokens, RANK_KEYS);
  if (args.metric === undefined) {
    throw new LexError("SYNTAX");
  }
  const metric = args.metric;
  const limit = parseRange(args.limit === undefined ? "3" : args.limit, 1, 20);
  validateMetric(metric);
  const ranked = colors.slice().sort((left, right) => {
    const difference = metricValue(right, metric) - metricValue(left, metric);
    if (difference !== 0) return difference;
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  });
  const selected = ranked.slice(0, limit).map((color) => color.ident);
  return `LEADERBOARD metric=${metric} top=${renderIds(selected)}`;
}

module.exports = { FILTER_KEYS, RANK_KEYS, applyFilter, applyLeaderboard };
