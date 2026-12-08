"use strict";

const { compareIds } = require("./registry");

function filterPalette(colors, role, low, high) {
  return colors
    .filter((color) => (role === "ALL" || color.role === role) &&
      low <= color.lum && color.lum <= high)
    .sort((a, b) => compareIds(a.ident, b.ident));
}

function leaderboard(colors, limit) {
  return colors
    .slice()
    .sort((a, b) => (b.score - a.score) || compareIds(a.ident, b.ident))
    .slice(0, Math.max(0, limit));
}

function luminanceExtremes(colors) {
  if (colors.length === 0) {
    return { min: 0, max: 0 };
  }
  let min = colors[0].lum;
  let max = colors[0].lum;
  for (const color of colors) {
    min = Math.min(min, color.lum);
    max = Math.max(max, color.lum);
  }
  return { min, max };
}

module.exports = { filterPalette, leaderboard, luminanceExtremes };
