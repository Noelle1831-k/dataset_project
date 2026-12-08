"use strict";

const { InputError, asChoice, asInt } = require("./lexer");

const FILTER_SOUNDS = ["all", "kick", "snare", "hat", "clap", "tom"];
const METRICS = ["hits", "density", "velocity", "energy"];

function scoreFor(pattern, metric, config) {
  if (metric === "hits") return pattern.hits();
  if (metric === "density") return pattern.density();
  if (metric === "velocity") return pattern.avgVelocity();
  if (metric === "energy") return pattern.energy(config);
  throw new InputError("BAD_CHOICE", "invalid metric");
}

function rankPatterns(patterns, metric, config) {
  return patterns.slice().sort((left, right) => {
    const leftScore = scoreFor(left, metric, config);
    const rightScore = scoreFor(right, metric, config);
    if (leftScore !== rightScore) return rightScore - leftScore;
    if (left.ident < right.ident) return -1;
    if (left.ident > right.ident) return 1;
    return 0;
  });
}

function selectTop(patterns, metric, top, config) {
  return rankPatterns(patterns, metric, config).slice(0, top);
}

function filterPatterns(repo, fields, config) {
  const sound = asChoice(fields, "sound", FILTER_SOUNDS, "all");
  const lowValue = asInt(fields, "min_hits", 0, 64, false);
  const highValue = asInt(fields, "max_hits", 0, 64, false);
  const order = asChoice(fields, "order", ["id"].concat(METRICS), "id");
  const top = asInt(fields, "top", 1, 100, false);
  const low = lowValue === undefined ? 0 : lowValue;
  const high = highValue === undefined ? 64 : highValue;
  if (high < low) throw new InputError("RANGE", "max_hits below min_hits");
  const source = sound === "all" ? repo.all() : repo.sound(sound);
  let selected = source.filter((pattern) => low <= pattern.hits() && pattern.hits() <= high);
  if (order === "id") {
    selected.sort((left, right) => left.ident < right.ident ? -1 : (left.ident > right.ident ? 1 : 0));
  } else {
    selected = rankPatterns(selected, order, config);
  }
  return top === undefined ? selected : selected.slice(0, top);
}

function renderFilterRow(pattern, config) {
  return `PATTERN id=${pattern.ident} sound=${pattern.sound} steps=${pattern.steps} hits=${pattern.hits()} density=${pattern.density()} velocity=${pattern.avgVelocity()} energy=${pattern.energy(config)}`;
}

module.exports = {
  FILTER_SOUNDS, METRICS, scoreFor, rankPatterns, selectTop, filterPatterns, renderFilterRow,
};
