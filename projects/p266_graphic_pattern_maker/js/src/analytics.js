"use strict";

const ranking = require("./ranking");

function summarize(canvas) {
  let filled = 0;
  let total = 0;
  for (let i = 0; i < canvas.cells.length; i += 1) {
    const value = canvas.cells[i];
    if (value !== 0) {
      filled += 1;
      total += value;
    }
  }
  const empty = canvas.cells.length - filled;
  let mean = 0;
  if (filled > 0) {
    mean = Math.floor(total / filled);
  }
  return {
    filled: filled,
    empty: empty,
    total: total,
    mean: mean,
    colors: ranking.histogram(canvas).size,
  };
}

function renderGrid(canvas) {
  const lines = [];
  for (let y = 0; y < canvas.height; y += 1) {
    let row = "";
    for (let x = 0; x < canvas.width; x += 1) {
      row += String(canvas.get(x, y));
    }
    lines.push(row);
  }
  return lines;
}

function statsLines(canvas) {
  if (canvas === null) {
    return ["ERR NOINIT"];
  }
  const stats = summarize(canvas);
  const lines = [
    "STATS filled=" + stats.filled + " empty=" + stats.empty +
      " colors=" + stats.colors + " sum=" + stats.total + " mean=" + stats.mean,
    ranking.rankLine(ranking.histogram(canvas)),
    "GRID",
  ];
  const grid = renderGrid(canvas);
  for (let i = 0; i < grid.length; i += 1) {
    lines.push(grid[i]);
  }
  return lines;
}

module.exports = { summarize, renderGrid, statsLines };
