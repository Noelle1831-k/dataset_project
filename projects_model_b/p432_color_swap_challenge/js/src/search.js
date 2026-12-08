"use strict";

const { COLOR_COUNT } = require("./domain");

function filterPositions(board, color) {
  const found = [];
  for (let y = 0; y < board.height; y += 1) {
    for (let x = 0; x < board.width; x += 1) {
      if (board.get(x, y) === color) {
        found.push({ x, y, c: color });
      }
    }
  }
  return found;
}

function colorCounts(board) {
  const counts = new Array(COLOR_COUNT).fill(0);
  for (const value of board.cells) {
    if (value >= 1 && value <= COLOR_COUNT) {
      counts[value - 1] += 1;
    }
  }
  return counts;
}

function leaderboard(board, limit = 3) {
  const counts = colorCounts(board);
  const ranked = [];
  for (let color = 1; color <= COLOR_COUNT; color += 1) {
    if (counts[color - 1] > 0) {
      ranked.push({ color, count: counts[color - 1] });
    }
  }
  ranked.sort((left, right) => left.count === right.count ? left.color - right.color : right.count - left.count);
  return ranked.slice(0, limit);
}

function columnLoads(board) {
  const loads = [];
  for (let x = 0; x < board.width; x += 1) {
    let occupied = 0;
    for (let y = 0; y < board.height; y += 1) {
      if (board.get(x, y) !== 0) {
        occupied += 1;
      }
    }
    loads.push(occupied);
  }
  return loads;
}

module.exports = { colorCounts, columnLoads, filterPositions, leaderboard };
