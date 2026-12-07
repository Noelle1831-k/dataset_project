"use strict";

const COLORS = ["RED", "BLUE", "GREEN", "YELLOW"];
const COLOR_ID = { RED: 0, BLUE: 1, GREEN: 2, YELLOW: 3 };

function parseColor(token) {
  if (typeof token !== "string") return undefined;
  const upper = token.toUpperCase();
  return Object.prototype.hasOwnProperty.call(COLOR_ID, upper) ? COLOR_ID[upper] : undefined;
}

function colorName(code) {
  return code >= 0 && code < COLORS.length ? COLORS[code] : "?";
}

function makeBlock(id, color, row, col) {
  return { id: id, color: color, row: row, col: col };
}

function makeLink(first, second, color) {
  const lo = Math.min(first, second);
  const hi = Math.max(first, second);
  return { a: lo, b: hi, color: color };
}

function adjacent(first, second) {
  return Math.abs(first.row - second.row) + Math.abs(first.col - second.col) === 1;
}

function inBounds(row, col, width, height) {
  return row >= 0 && col >= 0 && row < height && col < width;
}

function blockKey(block) {
  return [block.color, block.row, block.col, block.id];
}

module.exports = { COLORS, parseColor, colorName, makeBlock, makeLink, adjacent, inBounds, blockKey };
