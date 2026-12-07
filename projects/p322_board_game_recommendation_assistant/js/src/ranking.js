"use strict";

const parser = require("./parser");

const MIN_LIMIT = 1;
const MAX_LIMIT = 100;
const DURATION_WINDOW = 90;
const COMPLEXITY_WINDOW = 2;

function playerPoints(game, players) {
  if (game.minp <= players && players <= game.maxp) {
    return 300;
  }
  return 0;
}

function durationPoints(game, wanted) {
  const gap = parser.absInt(game.dur - wanted);
  if (gap <= 15) {
    return 200;
  }
  if (gap <= 45) {
    return 130;
  }
  if (gap <= 90) {
    return 60;
  }
  return 0;
}

function complexityPoints(game, wanted) {
  const gap = parser.absInt(game.cx - wanted);
  if (gap === 0) {
    return 150;
  }
  if (gap === 1) {
    return 90;
  }
  if (gap === 2) {
    return 30;
  }
  return 0;
}

function themePoints(game, wanted) {
  if (wanted === "any") {
    return 50;
  }
  if (game.theme === wanted) {
    return 100;
  }
  return 0;
}

function scoreGame(game, prefs) {
  let total = 0;
  total += playerPoints(game, prefs.players);
  total += durationPoints(game, prefs.dur);
  total += complexityPoints(game, prefs.cx);
  total += themePoints(game, prefs.theme);
  total += game.rating * 2;
  return total;
}

function eligible(game, prefs) {
  if (!(game.minp <= prefs.players && prefs.players <= game.maxp)) {
    return false;
  }
  if (parser.absInt(game.dur - prefs.dur) > DURATION_WINDOW) {
    return false;
  }
  if (parser.absInt(game.cx - prefs.cx) > COMPLEXITY_WINDOW) {
    return false;
  }
  return true;
}

function compareCandidates(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function cmdRec(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const limit = parser.parseIntStrict(tokens[1]);
  if (limit === null) {
    return ["ERR BAD_ARGS"];
  }
  if (limit < MIN_LIMIT || limit > MAX_LIMIT) {
    return ["ERR BAD_LIMIT"];
  }
  const prefs = store.prefs;
  const candidates = [];
  for (const game of store.games) {
    if (!eligible(game, prefs)) {
      continue;
    }
    candidates.push({ id: game.id, score: scoreGame(game, prefs) });
  }
  candidates.sort(compareCandidates);
  const shown = candidates.slice(0, limit);
  const lines = ["REC " + shown.length];
  for (const candidate of shown) {
    lines.push(candidate.id + " " + candidate.score);
  }
  return lines;
}

module.exports = {
  MIN_LIMIT,
  MAX_LIMIT,
  playerPoints,
  durationPoints,
  complexityPoints,
  themePoints,
  scoreGame,
  eligible,
  cmdRec,
};
