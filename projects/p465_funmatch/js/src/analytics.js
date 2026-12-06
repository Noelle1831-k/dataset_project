"use strict";

const parser = require("./parser");
const store = require("./store");

function accuracyBp(matches, moves) {
  if (moves <= 0) {
    return 0;
  }
  return Math.floor((matches * 10000) / moves);
}

function pairsLeft(game) {
  return Math.floor(game.count / 2) - game.matches;
}

function statsLine(game) {
  return (
    "STATS " +
    game.id +
    " " +
    game.status +
    " " +
    String(game.moves) +
    " " +
    String(game.matches) +
    " " +
    String(pairsLeft(game)) +
    " " +
    String(game.score) +
    " " +
    String(accuracyBp(game.matches, game.moves)) +
    " " +
    String(game.streak) +
    " " +
    String(game.best)
  );
}

function medianScore(games) {
  const values = games.map((game) => game.score).sort((a, b) => a - b);
  if (values.length === 0) {
    return 0;
  }
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function totalLine(games) {
  const all = store.allGames(games);
  let playing = 0;
  let won = 0;
  let total = 0;
  let best = 0;
  for (const game of all) {
    if (game.status === "won") {
      won += 1;
    } else {
      playing += 1;
    }
    total += game.score;
    if (game.best > best) {
      best = game.best;
    }
  }
  return (
    "STATS ALL " +
    String(all.length) +
    " " +
    String(playing) +
    " " +
    String(won) +
    " " +
    String(total) +
    " " +
    String(medianScore(all)) +
    " " +
    String(best)
  );
}

function handleStats(games, args) {
  if (!parser.expectArity(args, 1, 1)) {
    return ["ERR ARG_COUNT"];
  }
  if (args[0].toUpperCase() === "ALL") {
    return [totalLine(games)];
  }
  const game = store.findGame(games, args[0]);
  if (game === null) {
    return ["ERR NO_GAME"];
  }
  return [statsLine(game)];
}

module.exports = { accuracyBp, pairsLeft, statsLine, medianScore, totalLine, handleStats };
