"use strict";

const { parseIntStrict } = require("./parser");
const { pieceCells } = require("./store");

function maskLine(state, row) {
  const parts = [];
  for (let c = 0; c < state.size; c += 1) {
    if (state.grid[row][c] !== 0) {
      parts.push("#");
    } else {
      parts.push(".");
    }
  }
  return parts.join("");
}

function cmdState(state, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  if (!state.hasGame) {
    return ["ERR NO_GAME"];
  }
  const lines = ["GRID " + state.size];
  for (let r = 0; r < state.size; r += 1) {
    lines.push("ROW " + r + " " + maskLine(state, r));
  }
  let filled = 0;
  for (let r = 0; r < state.size; r += 1) {
    for (let c = 0; c < state.size; c += 1) {
      if (state.grid[r][c] !== 0) {
        filled += 1;
      }
    }
  }
  const active = state.active ? 1 : 0;
  lines.push(
    "STATE size=" + state.size + " score=" + state.score + " steps=" + state.steps +
      " filled=" + filled + " game=" + state.gameId + " active=" + active
  );
  return lines;
}

function cmdCell(state, args) {
  if (!state.hasGame) {
    return ["ERR NO_GAME"];
  }
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const row = parseIntStrict(args[0]);
  const col = parseIntStrict(args[1]);
  if (row === null || col === null) {
    return ["ERR ARGS"];
  }
  if (row < 0 || col < 0 || row >= state.size || col >= state.size) {
    return ["ERR RANGE"];
  }
  const value = state.grid[row][col] !== 0 ? 1 : 0;
  return ["CELL " + row + " " + col + " " + value];
}

function pieceSpan(index) {
  const cells = pieceCells(index);
  let height = 0;
  let width = 0;
  for (const cell of cells) {
    if (cell[0] > height) {
      height = cell[0];
    }
    if (cell[1] > width) {
      width = cell[1];
    }
  }
  return { height: height + 1, width: width + 1 };
}

module.exports = { maskLine, cmdState, cmdCell, pieceSpan };
