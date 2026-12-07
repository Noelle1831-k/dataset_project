"use strict";

const DEFAULTS = { seed: 1, players: 2, dice: 2, sides: 6 };
const LIMITS = {
  seed: [0, 2147483647],
  players: [1, 8],
  dice: [1, 6],
  sides: [2, 20],
};
const LCG_MULT = 1103515245;
const LCG_ADD = 12345;
const MOD_MASK = 0x7fffffff;
const MULT_HIGH = Math.floor(LCG_MULT / 65536);
const MULT_LOW = LCG_MULT % 65536;

function buildConfig(values) {
  const config = { ...DEFAULTS, ...values };
  for (const key of Object.keys(LIMITS)) {
    const [low, high] = LIMITS[key];
    if (!(config[key] >= low && config[key] <= high)) {
      return null;
    }
  }
  return config;
}

function advanceSeed(seed) {
  const low = seed % 65536;
  const high = Math.floor(seed / 65536);
  const middle = (low * MULT_HIGH + high * MULT_LOW) % 32768;
  const candidate = (low * MULT_LOW + middle * 65536) % 2147483648;
  return (candidate + LCG_ADD) & MOD_MASK;
}

function rollValues(seed, count, sides) {
  const values = [];
  let current = seed;
  for (let index = 0; index < count; index += 1) {
    current = advanceSeed(current);
    values.push((current % sides) + 1);
  }
  return { values, seed: current };
}

function makeRoll(seq, player, playerCount, values, seedAfter) {
  const total = values.reduce((sum, value) => sum + value, 0);
  return {
    seq,
    player,
    round: Math.floor((seq - 1) / playerCount) + 1,
    dice: values.slice(),
    total,
    seed_after: seedAfter,
  };
}

function playerId(turn, players) {
  return ((turn - 1) % players) + 1;
}

module.exports = { buildConfig, advanceSeed, makeRoll, playerId, rollValues };
