"use strict";

const { hue, luminance } = require("./domain");

function compareHex(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function topColors(photo, limit) {
  const ordered = Array.from(photo.colors.entries()).sort(
    (left, right) => (right[1] - left[1]) || compareHex(left[0], right[0]),
  );
  return ordered.slice(0, limit).map(([hex, count]) => ({ hex, count }));
}

function filterColors(photo, low, high, order, limit) {
  const matched = [];
  for (const [hex, count] of photo.colors.entries()) {
    const lum = luminance(hex);
    if (lum < low || lum > high) continue;
    matched.push({ hex, count, lum, hue: hue(hex) });
  }
  if (order === "count") {
    matched.sort((a, b) => (b.count - a.count) || compareHex(a.hex, b.hex));
  } else if (order === "lum") {
    matched.sort((a, b) => (a.lum - b.lum) || (a.hue - b.hue) || compareHex(a.hex, b.hex));
  } else if (order === "hue") {
    matched.sort((a, b) => (a.hue - b.hue) || (a.lum - b.lum) || compareHex(a.hex, b.hex));
  } else {
    matched.sort((a, b) => compareHex(a.hex, b.hex));
  }
  return { matched: matched.length, rows: matched.slice(0, limit) };
}

function leaderboard(registry, limit) {
  const rows = registry.active().map((photo) => ({
    id: photo.id,
    name: photo.name,
    unique: photo.colors.size,
    total: photo.total,
    score: photo.colors.size * 1000 + Math.min(photo.total, 999999),
  }));
  rows.sort((a, b) => (b.unique - a.unique) || (b.total - a.total) || compareHex(a.id, b.id));
  return rows.slice(0, limit);
}

module.exports = { compareHex, topColors, filterColors, leaderboard };
