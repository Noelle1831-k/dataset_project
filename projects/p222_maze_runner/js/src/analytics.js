"use strict";

function averageTicks(game) {
  if (game.level < 1) {
    return 0;
  }
  return Math.floor(game.totTicks / game.level);
}

function starsLeft(game) {
  return game.countStars();
}

function formatStats(game) {
  return (
    "STATS " +
    game.level +
    " " +
    game.score +
    " " +
    game.totTicks +
    " " +
    game.totMoves +
    " " +
    game.totBlocked +
    " " +
    game.totStars +
    " " +
    starsLeft(game) +
    " " +
    averageTicks(game)
  );
}

function cmdStats(game, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  return formatStats(game);
}

module.exports = { averageTicks, starsLeft, formatStats, cmdStats };
