// Predicate filters, canonical pitch rendering and leaderboard ranking.
"use strict";

const { scaleSpan } = require("./domain");

function filterPitches(scale, low, high) {
  const pitches = Array.from(scale.pitches.keys()).sort((a, b) => a - b);
  return pitches.filter((pitch) => low <= pitch && pitch <= high);
}

function formatPitches(pitches) {
  return pitches.map((pitch) => String(pitch)).join(",");
}

function rankScales(scales, limit) {
  const ordered = Array.from(scales);
  ordered.sort((left, right) => {
    const countDelta = right.pitches.size - left.pitches.size;
    if (countDelta !== 0) {
      return countDelta;
    }
    const spanDelta = scaleSpan(right) - scaleSpan(left);
    if (spanDelta !== 0) {
      return spanDelta;
    }
    if (left.root !== right.root) {
      return left.root - right.root;
    }
    if (left.sid < right.sid) {
      return -1;
    }
    if (left.sid > right.sid) {
      return 1;
    }
    return 0;
  });
  return ordered.slice(0, limit);
}

function leaderboardLines(scales, limit) {
  const total = scales.length;
  const shown = Math.min(limit, total);
  const lines = ["LEADERBOARD total=" + total + " shown=" + shown];
  const ranked = rankScales(scales, limit);
  for (let index = 0; index < ranked.length; index += 1) {
    const scale = ranked[index];
    lines.push(
      "RANK " + (index + 1) + " id=" + scale.sid
      + " count=" + scale.pitches.size
      + " span=" + scaleSpan(scale)
      + " root=" + scale.root
    );
  }
  return lines;
}

module.exports = { filterPitches, formatPitches, rankScales, leaderboardLines };
