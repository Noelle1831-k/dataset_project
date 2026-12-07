"use strict";

function averageScore(game) {
  if (game.validSwaps === 0) {
    return 0;
  }
  return Math.floor(game.score / game.validSwaps);
}

function colorSummary(game) {
  const pieces = [];
  for (let color = 0; color < game.colorCounts.length; color += 1) {
    pieces.push(color + ":" + game.colorCounts[color]);
  }
  return pieces.join(",");
}

function statsText(game) {
  const total = game.validSwaps + game.invalidSwaps;
  const average = averageScore(game);
  const colors = colorSummary(game);
  return "STATS swaps=" + total + " valid=" + game.validSwaps +
    " invalid=" + game.invalidSwaps + " cleared=" + game.totalCleared +
    " maxcombo=" + game.maxCombo + " avg=" + average +
    " colors=" + colors;
}

module.exports = {
  averageScore,
  colorSummary,
  statsText
};
