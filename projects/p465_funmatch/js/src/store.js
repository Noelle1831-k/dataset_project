"use strict";

const MODULUS = 2147483647;
const MULTIPLIER = 48271;
const MAX_GAMES = 200;
const MAX_CARDS = 64;
const HISTORY_LIMIT = 32;

const THEMES = {
  animals: ["cat", "dog", "owl", "fox", "bee", "frog"],
  sports: ["ball", "bat", "net", "goal", "club", "race"],
  emojis: ["grin", "wink", "heart", "star", "moon", "spark"],
  space: ["mars", "comet", "orbit", "lunar", "nova", "titan"],
};

function themeExists(theme) {
  return Object.prototype.hasOwnProperty.call(THEMES, theme);
}

function validateDims(rows, cols) {
  if (rows < 1 || rows > 8) {
    return false;
  }
  if (cols < 1 || cols > 8) {
    return false;
  }
  const area = rows * cols;
  if (area < 2 || area > MAX_CARDS) {
    return false;
  }
  return area % 2 === 0;
}

function seedFor(gid, theme, count) {
  let state = 1;
  const material = gid + "|" + theme + "|" + String(count);
  for (let i = 0; i < material.length; i += 1) {
    state = (state * 131 + material.charCodeAt(i)) % MODULUS;
  }
  if (state <= 0) {
    state = 1;
  }
  return state;
}

function nextRandom(state) {
  return (state * MULTIPLIER) % MODULUS;
}

function buildDeck(theme, count) {
  const palette = THEMES[theme];
  const pairs = Math.floor(count / 2);
  const deck = [];
  for (let pair = 0; pair < pairs; pair += 1) {
    const symbol = palette[pair % palette.length] + "-" + String(pair + 1);
    deck.push(symbol);
    deck.push(symbol);
  }
  return deck;
}

function shuffleDeck(deck, seed) {
  let state = seed;
  for (let i = deck.length - 1; i > 0; i -= 1) {
    state = nextRandom(state);
    const j = state % (i + 1);
    if (i !== j) {
      const swap = deck[i];
      deck[i] = deck[j];
      deck[j] = swap;
    }
  }
}

function createGame(gid, theme, rows, cols) {
  const count = rows * cols;
  const deck = buildDeck(theme, count);
  shuffleDeck(deck, seedFor(gid, theme, count));
  return {
    id: gid,
    theme,
    rows,
    cols,
    count,
    cards: deck,
    state: new Array(count).fill(0),
    score: 0,
    moves: 0,
    matches: 0,
    streak: 0,
    best: 0,
    pending: -1,
    status: "playing",
    history: [],
  };
}

function findGame(store, gid) {
  const game = store[gid];
  return game === undefined ? null : game;
}

function addGame(store, game) {
  if (Object.keys(store).length >= MAX_GAMES) {
    return false;
  }
  store[game.id] = game;
  return true;
}

function removeGame(store, gid) {
  if (store[gid] === undefined) {
    return false;
  }
  delete store[gid];
  return true;
}

function allGames(store) {
  return Object.keys(store).map((key) => store[key]);
}

module.exports = {
  MODULUS,
  MULTIPLIER,
  MAX_GAMES,
  MAX_CARDS,
  HISTORY_LIMIT,
  THEMES,
  themeExists,
  validateDims,
  seedFor,
  buildDeck,
  shuffleDeck,
  createGame,
  findGame,
  addGame,
  removeGame,
  allGames,
};
