"use strict";

const history = require("./history");
const { parseInteger } = require("./parser");

function stateLine(game) {
  if (!game.active) {
    return `STATE level=0 row=0 col=0 moves=0 ticks=0 status=IDLE history=0 runs=${game.runs.length}`;
  }
  const status = game.completed ? "COMPLETE" : "ACTIVE";
  return `STATE level=${game.level} row=${game.row} col=${game.col} moves=${game.moves} ticks=${game.ticks} status=${status} history=${history.depth(game)} runs=${game.runs.length}`;
}

function mapRegion(game, args) {
  if (!game.active) {
    return ["ERR STATE"];
  }
  const values = args.map((token) => parseInteger(token));
  if (values.some((value) => value === null)) {
    return ["ERR ARG"];
  }
  const [r1, c1, r2, c2] = values;
  const maze = game.levels[game.level - 1];
  if (r1 < 0 || c1 < 0 || r2 >= maze.rows || c2 >= maze.cols) {
    return ["ERR BOUNDS"];
  }
  if (r1 > r2 || c1 > c2) {
    return ["ERR BOUNDS"];
  }
  const lines = [];
  let row = r1;
  while (row <= r2) {
    const chars = [];
    let col = c1;
    while (col <= c2) {
      chars.push(game.cellChar(row, col));
      col += 1;
    }
    lines.push(chars.join(""));
    row += 1;
  }
  return lines;
}

module.exports = { stateLine, mapRegion };
