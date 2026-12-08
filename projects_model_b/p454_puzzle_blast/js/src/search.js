"use strict";

const { ParseError } = require("./lexer");
const { createRegistry } = require("./registry");

function filterColor(state, color) {
  if (color < 1 || color > state.colors) throw new ParseError("ERR BOUNDS");
  const reg = createRegistry(state);
  const count = reg.countColor(color);
  return "FILTER color=" + color + " count=" + count +
    " pct=" + reg.basisPoints(count) + " cleared=" + reg.clearedCount(color);
}

function lookupCell(state, x, y) {
  if (x < 0 || x >= state.width || y < 0 || y >= state.height) {
    throw new ParseError("ERR BOUNDS");
  }
  return "CELL x=" + x + " y=" + y + " color=" + state.board[y][x];
}

function rankColors(state, limit) {
  if (limit < 1 || limit > state.colors) throw new ParseError("ERR BOUNDS");
  const colors = [];
  for (let color = 1; color <= state.colors; color += 1) colors.push(color);
  colors.sort((a, b) => {
    const countA = state.cleared[a] || 0;
    const countB = state.cleared[b] || 0;
    return (countB - countA) || (a - b);
  });
  const lines = ["RANK k=" + limit];
  const shown = colors.slice(0, limit);
  for (let index = 0; index < shown.length; index += 1) {
    const color = shown[index];
    lines.push("RANKROW pos=" + (index + 1) + " color=" + color +
      " cleared=" + (state.cleared[color] || 0));
  }
  return lines;
}

module.exports = { filterColor, lookupCell, rankColors };
