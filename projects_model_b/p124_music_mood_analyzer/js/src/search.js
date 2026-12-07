"use strict";

const { DESCRIPTORS, KEYS, computeProfile } = require("./domain");
const { readInt, readToken, rejectUnknown, toPairs } = require("./lexer");

const FILTER_KEYS = ["descriptor", "minScore", "maxScore", "key"];
const LEADERBOARD_KEYS = ["top", "metric"];
const METRICS = ["score", "energy", "calm"];

function byIdent(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function filterTracks(registry, tokens) {
  const pairs = toPairs(tokens);
  if (pairs === null || !rejectUnknown(pairs, FILTER_KEYS)) {
    return ["ERR SYNTAX"];
  }
  const descriptor = readToken(pairs, "descriptor", DESCRIPTORS, false);
  const key = readToken(pairs, "key", KEYS, false);
  const minScore = readInt(pairs, "minScore", 0, 10000, false);
  const maxScore = readInt(pairs, "maxScore", 0, 10000, false);
  if (!descriptor.ok || !key.ok || !minScore.ok || !maxScore.ok) {
    return ["ERR ARG"];
  }
  const wantDescriptor = "descriptor" in pairs ? descriptor.value : null;
  const wantKey = "key" in pairs ? key.value : null;
  const low = "minScore" in pairs ? minScore.value : 0;
  const high = "maxScore" in pairs ? maxScore.value : 10000;
  const matches = [];
  for (const track of registry.sortedTracks()) {
    const profile = computeProfile(track);
    if (wantKey !== null && track.key !== wantKey) {
      continue;
    }
    if (wantDescriptor !== null && profile.descriptor !== wantDescriptor) {
      continue;
    }
    if (profile.score < low || profile.score > high) {
      continue;
    }
    matches.push({ track, profile });
  }
  const lines = ["OK FILTER count=" + matches.length];
  for (const match of matches) {
    lines.push("MATCH " + match.track.ident + " " + match.profile.descriptor + " score=" + match.profile.score);
  }
  return lines;
}

function metricValue(profile, metric) {
  if (metric === "energy") {
    return profile.energy;
  }
  if (metric === "calm") {
    return profile.calmness;
  }
  return profile.score;
}

function leaderboard(registry, tokens) {
  const pairs = toPairs(tokens);
  if (pairs === null || !rejectUnknown(pairs, LEADERBOARD_KEYS)) {
    return ["ERR SYNTAX"];
  }
  const top = readInt(pairs, "top", 1, 32, false);
  const metric = readToken(pairs, "metric", METRICS, false);
  if (!top.ok || !metric.ok) {
    return ["ERR ARG"];
  }
  const limit = "top" in pairs ? top.value : 3;
  const chosen = "metric" in pairs ? metric.value : "score";
  const rows = registry.sortedTracks().map((track) => {
    const profile = computeProfile(track);
    return { track, profile, value: metricValue(profile, chosen) };
  });
  rows.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    if (left.profile.score !== right.profile.score) {
      return right.profile.score - left.profile.score;
    }
    return byIdent(left.track, right.track);
  });
  const lines = [];
  rows.slice(0, limit).forEach((row, index) => {
    if (chosen === "score") {
      lines.push("RANK " + (index + 1) + " " + row.track.ident + " score=" + row.value);
    } else {
      lines.push("RANK " + (index + 1) + " " + row.track.ident + " " + chosen + "=" + row.value + " score=" + row.profile.score);
    }
  });
  const returned = Math.min(limit, rows.length);
  lines.push("OK LEADERBOARD returned=" + returned + " total=" + rows.length);
  return lines;
}

module.exports = { FILTER_KEYS, LEADERBOARD_KEYS, METRICS, filterTracks, metricValue, leaderboard };
