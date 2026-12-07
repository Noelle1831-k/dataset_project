"use strict";

const parser = require("./parser");

const S_THEME = 1;
const S_PLAYERS = 2;
const S_CXMAX = 3;
const S_DURMAX = 4;
const S_RATINGMIN = 5;

const SEARCH_BY_TOKEN = {
  theme: S_THEME,
  players: S_PLAYERS,
  cxmax: S_CXMAX,
  durmax: S_DURMAX,
  ratingmin: S_RATINGMIN,
};

function matches(game, mode, needle, bound) {
  if (mode === S_THEME) {
    return game.theme === needle;
  }
  if (mode === S_PLAYERS) {
    return game.minp <= bound && bound <= game.maxp;
  }
  if (mode === S_CXMAX) {
    return game.cx <= bound;
  }
  if (mode === S_DURMAX) {
    return game.dur <= bound;
  }
  if (mode === S_RATINGMIN) {
    return game.rating >= bound;
  }
  return false;
}

function compareRows(left, right) {
  if (left.rating !== right.rating) {
    return right.rating - left.rating;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function formatRow(game) {
  return game.id + " " + game.name + " " + game.rating + " " + game.cx + " " + game.dur;
}

function cmdSearch(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR BAD_ARGS"];
  }
  let mode = 0;
  if (Object.prototype.hasOwnProperty.call(SEARCH_BY_TOKEN, tokens[1])) {
    mode = SEARCH_BY_TOKEN[tokens[1]];
  }
  if (mode === 0) {
    return ["ERR BAD_FIELD"];
  }
  const needle = tokens[2];
  let bound = 0;
  if (mode === S_THEME) {
    if (!parser.isWord(needle, parser.MAX_THEME_LEN)) {
      return ["ERR BAD_VALUE"];
    }
  } else {
    const value = parser.parseIntStrict(needle);
    if (value === null) {
      return ["ERR BAD_VALUE"];
    }
    bound = value;
  }
  const hits = [];
  for (const game of store.games) {
    if (matches(game, mode, needle, bound)) {
      hits.push(game);
    }
  }
  hits.sort(compareRows);
  const lines = ["SEARCH " + hits.length];
  for (const game of hits) {
    lines.push(formatRow(game));
  }
  return lines;
}

module.exports = {
  S_THEME,
  S_PLAYERS,
  S_CXMAX,
  S_DURMAX,
  S_RATINGMIN,
  matches,
  compareRows,
  formatRow,
  cmdSearch,
};
