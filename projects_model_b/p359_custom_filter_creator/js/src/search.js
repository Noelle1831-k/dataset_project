"use strict";

const { scoreOf } = require("./domain");
const { decodeBounded, decodeInt, decodeWord } = require("./lexer");
const { formatMatch } = require("./metrics");

const RANGE_KEYS = ["brightness", "contrast", "saturation", "score", "applies"];

function metricValue(preset, key) {
  // Resolve a filterable key to its integer value.
  if (key === "score") {
    return scoreOf(preset);
  }
  return preset[key];
}

function select(registry, fields) {
  // Filter presets by an inclusive integer window plus optional effect.
  if (fields.key === undefined || fields.min === undefined || fields.max === undefined) {
    return { lines: [], err: "MISSING_ARG" };
  }
  if (!RANGE_KEYS.includes(fields.key)) {
    return { lines: [], err: "BAD_KEY" };
  }
  const low = decodeInt(fields.min);
  if (low.err !== null) {
    return { lines: [], err: low.err };
  }
  const high = decodeInt(fields.max);
  if (high.err !== null) {
    return { lines: [], err: high.err };
  }
  if (low.value > high.value) {
    return { lines: [], err: "RANGE" };
  }
  let effect = null;
  if (fields.effect !== undefined) {
    const decoded = decodeWord(fields.effect, ["NONE", "BLUR", "SHARPEN"]);
    if (decoded.err !== null) {
      return { lines: [], err: decoded.err };
    }
    effect = decoded.value;
  }
  for (const extra of Object.keys(fields)) {
    if (!["key", "min", "max", "effect"].includes(extra)) {
      return { lines: [], err: "BAD_KEY" };
    }
  }
  const matches = [];
  for (const preset of registry.sortedPresets()) {
    const value = metricValue(preset, fields.key);
    if (value < low.value || value > high.value) {
      continue;
    }
    if (effect !== null && preset.effect !== effect) {
      continue;
    }
    matches.push(preset);
  }
  const lines = [`FILTER count=${matches.length}`];
  for (const preset of matches) {
    lines.push(formatMatch(preset));
  }
  return { lines, err: null };
}

function rank(registry, fields) {
  // Top-N leaderboard ordered by score desc then id asc.
  if (fields.n === undefined) {
    return { lines: [], err: "MISSING_ARG" };
  }
  const decoded = decodeBounded(fields.n, 1, 100000);
  if (decoded.err !== null) {
    return { lines: [], err: decoded.err };
  }
  for (const extra of Object.keys(fields)) {
    if (extra !== "n") {
      return { lines: [], err: "BAD_KEY" };
    }
  }
  if (registry.isEmpty()) {
    return { lines: [], err: "EMPTY" };
  }
  const ordered = registry.sortedPresets().slice().sort((left, right) => {
    const delta = scoreOf(right) - scoreOf(left);
    if (delta !== 0) {
      return delta;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const picked = ordered.slice(0, decoded.value);
  const lines = [`RANK count=${picked.length}`];
  picked.forEach((preset, index) => {
    lines.push(`RANK ${index + 1} id=${preset.id} score=${scoreOf(preset)}`);
  });
  return { lines, err: null };
}

module.exports = { metricValue, select, rank, RANGE_KEYS };
