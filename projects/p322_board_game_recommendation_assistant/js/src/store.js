"use strict";

const MAX_GAMES = 200;
const MAX_HISTORY = 512;

const DEFAULT_PLAYERS = 4;
const DEFAULT_DURATION = 60;
const DEFAULT_COMPLEXITY = 3;
const DEFAULT_THEME = "any";

function newStore() {
  return {
    games: [],
    prefs: {
      players: DEFAULT_PLAYERS,
      dur: DEFAULT_DURATION,
      cx: DEFAULT_COMPLEXITY,
      theme: DEFAULT_THEME,
    },
    hist: [],
    adds: 0,
    undos: 0,
  };
}

function cloneGame(game) {
  return {
    id: game.id,
    name: game.name,
    minp: game.minp,
    maxp: game.maxp,
    dur: game.dur,
    cx: game.cx,
    rating: game.rating,
    theme: game.theme,
  };
}

function findGame(store, gameId) {
  for (const game of store.games) {
    if (game.id === gameId) {
      return game;
    }
  }
  return undefined;
}

function indexOf(store, gameId) {
  let position = 0;
  for (const game of store.games) {
    if (game.id === gameId) {
      return position;
    }
    position += 1;
  }
  return -1;
}

function insertGame(store, game) {
  if (store.games.length >= MAX_GAMES) {
    return false;
  }
  store.games.push(cloneGame(game));
  return true;
}

function removeGame(store, gameId) {
  const position = indexOf(store, gameId);
  if (position < 0) {
    return false;
  }
  store.games.splice(position, 1);
  return true;
}

function gameCount(store) {
  return store.games.length;
}

module.exports = {
  MAX_GAMES,
  MAX_HISTORY,
  DEFAULT_PLAYERS,
  DEFAULT_DURATION,
  DEFAULT_COMPLEXITY,
  DEFAULT_THEME,
  newStore,
  cloneGame,
  findGame,
  indexOf,
  insertGame,
  removeGame,
  gameCount,
};
