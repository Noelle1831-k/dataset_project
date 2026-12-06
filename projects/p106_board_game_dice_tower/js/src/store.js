"use strict";

const MODULUS = 2147483647;
const MULTIPLIER = 48271;
const MAX_ROLLS = 400;
const MAX_HISTORY = 48;

function nextRng(state) {
  const value = (state.rng * MULTIPLIER) % MODULUS;
  state.rng = value;
  return value;
}

function makeStore(sides, dice, levels, seed) {
  let stream = seed % MODULUS;
  if (stream <= 0) {
    stream += MODULUS - 1;
  }
  return {
    sides: sides,
    dice: dice,
    levels: levels,
    seed: seed,
    rng: stream,
    rolls: [],
    nextId: 1,
    history: [],
    inited: false,
  };
}

function addRoll(state, faces) {
  const total = faces.reduce((acc, face) => acc + face, 0);
  const roll = { id: state.nextId, faces: faces.slice(), total: total };
  state.rolls.push(roll);
  state.nextId += 1;
  return roll;
}

function findRoll(state, rollId) {
  let index = 0;
  while (index < state.rolls.length) {
    const roll = state.rolls[index];
    if (roll.id === rollId) {
      return roll;
    }
    index += 1;
  }
  return null;
}

function isFull(state) {
  return state.rolls.length >= MAX_ROLLS;
}

function configOf(state) {
  return [state.sides, state.dice, state.levels];
}

function applyConfig(state, sides, dice, levels) {
  state.sides = sides;
  state.dice = dice;
  state.levels = levels;
}

module.exports = {
  MODULUS,
  MULTIPLIER,
  MAX_ROLLS,
  MAX_HISTORY,
  nextRng,
  makeStore,
  addRoll,
  findRoll,
  isFull,
  configOf,
  applyConfig,
};
