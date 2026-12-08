"use strict";

const MODE_NOTE = 1;
const MODE_INTERVAL = 2;
const MODE_NAMES = { 1: "NOTE", 2: "INTERVAL" };
const MODE_CODES = { NOTE: MODE_NOTE, INTERVAL: MODE_INTERVAL };
const LEVEL_UP_STREAK = 3;
const MAX_LEVEL = 5;
const BASE_ITEMS = 4;

function modeLabel(code) {
  return MODE_NAMES[code] || "NOTE";
}

function modeCode(text) {
  return MODE_CODES[text];
}

function signatureOf(eid) {
  let total = 0;
  for (let index = 0; index < eid.length; index += 1) {
    total += (index + 1) * eid.charCodeAt(index);
  }
  return total;
}

function buildExercise(eid, mode, level, seed) {
  return {
    eid,
    mode,
    level,
    seed,
    signature: signatureOf(eid),
    attempts: 0,
    correct: 0,
    streak: 0,
    bestStreak: 0,
    latencyTotal: 0,
    levelUps: 0
  };
}

function cloneExercise(exercise) {
  return Object.assign({}, exercise);
}

function expectedAnswer(exercise, q) {
  const base = exercise.signature + exercise.seed;
  if (exercise.mode === MODE_NOTE) {
    return ((base + (q + 1) * 7 + exercise.level * 5) % 12) + 1;
  }
  return ((base + (q + 1) * 5 + exercise.level * 3) % 12) + 1;
}

function itemCap(exercise) {
  return BASE_ITEMS + exercise.level;
}

function accuracyBp(correct, attempts) {
  if (attempts <= 0) {
    return 0;
  }
  return Math.floor((10000 * correct) / attempts);
}

module.exports = {
  MODE_NOTE,
  MODE_INTERVAL,
  MODE_NAMES,
  MODE_CODES,
  LEVEL_UP_STREAK,
  MAX_LEVEL,
  BASE_ITEMS,
  modeLabel,
  modeCode,
  signatureOf,
  buildExercise,
  cloneExercise,
  expectedAnswer,
  itemCap,
  accuracyBp
};
