"use strict";

function colorCounts(game) {
  const counts = new Array(game.colors).fill(0);
  for (const cells of game.board) {
    for (const value of cells) {
      if (value >= 0 && value < game.colors) {
        counts[value] += 1;
      }
    }
  }
  return counts;
}

function meanColor(game, counts, total) {
  if (total === 0) {
    return 0;
  }
  let weighted = 0;
  for (let color = 0; color < game.colors; color += 1) {
    weighted += color * counts[color];
  }
  return Math.floor(weighted / total);
}

function reportStats(game) {
  const counts = colorCounts(game);
  const total = game.n * game.n;
  const mean = meanColor(game, counts, total);
  const lines = [
    "STATS score=" + game.score + " cleared=" + game.cleared +
      " moves_used=" + game.movesUsed + " total=" + total + " mean=" + mean,
  ];
  for (let color = 0; color < game.colors; color += 1) {
    lines.push("C " + color + " " + counts[color]);
  }
  return lines;
}

module.exports = { colorCounts, meanColor, reportStats };
