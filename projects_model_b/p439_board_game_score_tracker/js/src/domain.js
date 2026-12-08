"use strict";

// Player entities, scoring constants and pure state transitions.

const MIN_SCORE = 0;
const MAX_SCORE = 9999;
const MAX_DELTA = 500;
const ALERT_SCORE = 1000;
const OUTLIER_DELTA = 25;
const MIN_ID = 1;
const MAX_ID = 999999;

function createPlayer(pid, name, game) {
  return { pid, name, game, score: MIN_SCORE, plays: 0 };
}

function playerState(player) {
  return [player.score, player.plays];
}

function restorePlayer(player, state) {
  player.score = state[0];
  player.plays = state[1];
  return player;
}

function clampScore(value) {
  if (value < MIN_SCORE) {
    return MIN_SCORE;
  }
  if (value > MAX_SCORE) {
    return MAX_SCORE;
  }
  return value;
}

function applyDelta(player, delta) {
  const before = player.score;
  const raw = before + delta;
  const after = clampScore(raw);
  const clamped = after === raw ? 0 : 1;
  player.score = after;
  player.plays += 1;
  const alert = before < ALERT_SCORE && after >= ALERT_SCORE ? 1 : 0;
  return { clamped, alert };
}

function isValidPlayer(player) {
  if (player.pid < MIN_ID || player.pid > MAX_ID) {
    return false;
  }
  if (!player.name || !player.game) {
    return false;
  }
  if (player.score < MIN_SCORE || player.score > MAX_SCORE) {
    return false;
  }
  return player.plays >= 0;
}

module.exports = {
  MIN_SCORE,
  MAX_SCORE,
  MAX_DELTA,
  ALERT_SCORE,
  OUTLIER_DELTA,
  MIN_ID,
  MAX_ID,
  createPlayer,
  playerState,
  restorePlayer,
  clampScore,
  applyDelta,
  isValidPlayer,
};
