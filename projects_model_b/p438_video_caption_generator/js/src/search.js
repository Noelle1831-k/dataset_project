"use strict";
const { onlyKeys, parseIntStrict, validTag } = require("./lexer");

const METRICS = ["cues", "coverage", "chars"];

function metricValue(video, metric) {
  if (metric === "cues") return video.cues.length;
  if (metric === "coverage") {
    let covered = 0;
    for (const cue of video.cues) covered += cue.durMs;
    return Math.floor((covered * 10000) / video.durMs);
  }
  let chars = 0;
  for (const cue of video.cues) chars += cue.text.length;
  return chars;
}

function filterVideos(registry, lang, minMs, maxMs) {
  const selected = [];
  for (const video of registry.videos()) {
    if (lang !== undefined && video.lang !== lang) continue;
    if (minMs !== undefined && video.durMs < minMs) continue;
    if (maxMs !== undefined && video.durMs > maxMs) continue;
    selected.push(video);
  }
  return selected;
}

function rankVideos(videos, metric, limit) {
  const ordered = videos.slice().sort((left, right) => {
    const delta = metricValue(right, metric) - metricValue(left, metric);
    if (delta !== 0) return delta;
    if (left.vid < right.vid) return -1;
    if (left.vid > right.vid) return 1;
    return 0;
  });
  return ordered.slice(0, limit);
}

function decodeLeaderboard(pairs, registry) {
  const problem = onlyKeys(pairs, ["metric", "limit", "lang", "min_ms", "max_ms"]);
  if (problem) return { selected: null, metric: null, error: problem };
  if (pairs.metric === undefined || pairs.limit === undefined) {
    return { selected: null, metric: null, error: "ARG" };
  }
  if (!METRICS.includes(pairs.metric)) {
    return { selected: null, metric: null, error: "ARG" };
  }
  const limit = parseIntStrict(pairs.limit, 1, 100);
  if (limit.error) return { selected: null, metric: null, error: limit.error };
  if (pairs.lang !== undefined && !validTag(pairs.lang, 12)) {
    return { selected: null, metric: null, error: "ARG" };
  }
  let low;
  let high;
  if (pairs.min_ms !== undefined) {
    const decoded = parseIntStrict(pairs.min_ms, 0, 3600000);
    if (decoded.error) return { selected: null, metric: null, error: decoded.error };
    low = decoded.value;
  }
  if (pairs.max_ms !== undefined) {
    const decoded = parseIntStrict(pairs.max_ms, 0, 3600000);
    if (decoded.error) return { selected: null, metric: null, error: decoded.error };
    high = decoded.value;
  }
  if (low !== undefined && high !== undefined && low > high) {
    return { selected: null, metric: null, error: "RANGE" };
  }
  const filtered = filterVideos(registry, pairs.lang, low, high);
  return { selected: rankVideos(filtered, pairs.metric, limit.value),
    metric: pairs.metric, error: null };
}

module.exports = { METRICS, metricValue, filterVideos, rankVideos, decodeLeaderboard };
