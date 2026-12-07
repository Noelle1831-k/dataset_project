"use strict";

const { paletteStats } = require("./metrics");
const { compareIds } = require("./registry");

function sortColors(colors) {
  return colors.slice().sort((left, right) => {
    if (left.hue !== right.hue) return left.hue - right.hue;
    if (left.lum !== right.lum) return right.lum - left.lum;
    if (left.hex !== right.hex) return left.hex < right.hex ? -1 : 1;
    if (left.note === right.note) return 0;
    return left.note < right.note ? -1 : 1;
  });
}

function statValue(palette, sortKey) {
  const stats = paletteStats(palette);
  if (sortKey === "count") return stats.count;
  if (sortKey === "contrast") return stats.contrast;
  return stats.balance;
}

function filterPalettes(registry, category, sortKey, limit) {
  const candidates = registry.values().filter((palette) => (
    category === "all" || palette.category === category
  ));
  if (sortKey === "name") {
    candidates.sort((left, right) => {
      if (left.name !== right.name) return left.name < right.name ? -1 : 1;
      return compareIds(left.pid, right.pid);
    });
  } else {
    candidates.sort((left, right) => {
      const delta = statValue(right, sortKey) - statValue(left, sortKey);
      return delta !== 0 ? delta : compareIds(left.pid, right.pid);
    });
  }
  const rows = candidates.slice(0, limit).map((palette) => ({
    palette,
    stats: paletteStats(palette),
  }));
  return { matched: candidates.length, rows };
}

function rankPalettes(registry, metric, limit) {
  const valueOf = (palette) => {
    if (metric === "count") return palette.colors.length;
    return paletteStats(palette)[metric];
  };
  const ordered = registry.values().slice().sort((left, right) => {
    const delta = valueOf(right) - valueOf(left);
    return delta !== 0 ? delta : compareIds(left.pid, right.pid);
  });
  const rows = ordered.slice(0, limit).map((palette) => ({
    palette,
    value: valueOf(palette),
  }));
  return { total: ordered.length, rows };
}

module.exports = { sortColors, statValue, filterPalettes, rankPalettes };
