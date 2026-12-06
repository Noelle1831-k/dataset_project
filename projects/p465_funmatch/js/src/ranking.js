"use strict";

const parser = require("./parser");
const store = require("./store");

const RANK_LIMIT = 100;

function rankKey(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.matches !== b.matches) {
    return b.matches - a.matches;
  }
  if (a.moves !== b.moves) {
    return a.moves - b.moves;
  }
  if (a.id === b.id) {
    return 0;
  }
  return a.id < b.id ? -1 : 1;
}

function collectRanked(games, theme) {
  const pool = [];
  for (const game of store.allGames(games)) {
    if (game.theme === theme) {
      pool.push(game);
    }
  }
  pool.sort(rankKey);
  return pool;
}

function clampK(text) {
  const value = parser.toInt(text);
  if (value === null || value < 1 || value > RANK_LIMIT) {
    return -1;
  }
  return value;
}

function handleRank(games, args) {
  if (!parser.expectArity(args, 2, 2)) {
    return ["ERR ARG_COUNT"];
  }
  const theme = args[0].toLowerCase();
  if (!store.themeExists(theme)) {
    return ["ERR THEME"];
  }
  const width = clampK(args[1]);
  if (width < 0) {
    return ["ERR RANGE"];
  }
  const pool = collectRanked(games, theme);
  const take = Math.min(width, pool.length);
  const lines = ["RANK " + String(take)];
  for (let position = 0; position < take; position += 1) {
    const game = pool[position];
    lines.push(
      "R " +
        String(position + 1) +
        " " +
        game.id +
        " " +
        String(game.score) +
        " " +
        String(game.matches)
    );
  }
  return lines;
}

module.exports = { RANK_LIMIT, rankKey, collectRanked, clampK, handleRank };
