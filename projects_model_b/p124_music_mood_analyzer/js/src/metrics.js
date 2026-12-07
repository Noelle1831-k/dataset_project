"use strict";

const { DESCRIPTORS, computeProfile } = require("./domain");
const { rejectUnknown, readToken, toPairs } = require("./lexer");

const REPORT_KEYS = ["bucket"];
const BUCKET_MODES = ["descriptor", "key"];

function meanOf(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  if (values.length === 0) {
    return 0;
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function spreadOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let low = values[0];
  let high = values[0];
  for (const value of values) {
    low = Math.min(low, value);
    high = Math.max(high, value);
  }
  return high - low;
}

function bucketReport(registry, tokens) {
  const pairs = toPairs(tokens);
  if (pairs === null || !rejectUnknown(pairs, REPORT_KEYS)) {
    return ["ERR SYNTAX"];
  }
  const mode = readToken(pairs, "bucket", BUCKET_MODES, false);
  if (!mode.ok) {
    return ["ERR ARG"];
  }
  const chosen = "bucket" in pairs ? mode.value : "descriptor";
  const groups = Object.create(null);
  const allScores = [];
  for (const track of registry.sortedTracks()) {
    const profile = computeProfile(track);
    const name = chosen === "key" ? track.key : profile.descriptor;
    if (!(name in groups)) {
      groups[name] = [];
    }
    groups[name].push(profile.score);
    allScores.push(profile.score);
  }
  const names = Object.keys(groups).sort((left, right) => (left < right ? -1 : left > right ? 1 : 0));
  const lines = [];
  for (const name of names) {
    const scores = groups[name];
    lines.push("BUCKET " + name + " count=" + scores.length + " mean=" + meanOf(scores));
  }
  lines.push("TOTAL " + allScores.length + " mean=" + meanOf(allScores) + " median=" + medianOf(allScores));
  lines.push("OK REPORT buckets=" + names.length);
  return lines;
}

function renderProfile(profile) {
  return "PROFILE descriptor=" + profile.descriptor + " energy=" + profile.energy +
    " calmness=" + profile.calmness + " happiness=" + profile.happiness +
    " valence=" + profile.valence + " score=" + profile.score;
}

function describe(profile) {
  return DESCRIPTORS.includes(profile.descriptor) ? profile.descriptor : "BALANCED";
}

module.exports = {
  REPORT_KEYS,
  BUCKET_MODES,
  meanOf,
  medianOf,
  spreadOf,
  bucketReport,
  renderProfile,
  describe,
};
